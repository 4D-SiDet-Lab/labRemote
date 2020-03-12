#include "EquipConf.h"

#include <iostream>
#include <fstream>
#include <algorithm>
#include <string>

#include "PowerSupplyRegistry.h"

////////////////////
// Configuration
////////////////////

EquipConf::EquipConf()
{
}

EquipConf::~EquipConf()
{
}

EquipConf::EquipConf(const std::string& hardwareConfigFile)
{
  setHardwareConfig(hardwareConfigFile);
}

EquipConf::EquipConf(json hardwareConfig)
{
  setHardwareConfig(hardwareConfig);
}

bool EquipConf::setHardwareConfig(const std::string& hardwareConfigFile)
{
  //load JSON object from file
  std::ifstream i(hardwareConfigFile);
  i >> m_hardwareConfig;
  //determine missing parameters, if any and requested
  return autoConfigure();
}

bool EquipConf::setHardwareConfig(json hardwareConfig)
{
  //store JSON config file
  m_hardwareConfig = hardwareConfig;
  //determine missing parameters, if any and requested
  return autoConfigure(); 
}

json EquipConf::getDeviceConf(const std::string& label)
{
  for (auto& hw : m_hardwareConfig["hardware"].items()) {
    //check label 
    if (hw.key() == label) return hw.value();
  }
  return json();
}

template <class T> T& EquipConf::getProperty(const std::string& label, const std::string& key)
{
  json& deviceConf = getDeviceConf(label);
  if (not deviceConf.contains(key)) {
    std::cerr << "Property " << key << " not found for device: " << label << std::endl;
  }
  return deviceConf[key];
}

template <class T> const T EquipConf::getPropertyConst(const std::string& label, const std::string& key)
{
  json& deviceConf = getDeviceConf(label);
  if (not deviceConf.contains(key)) {
    std::cerr << "Property " << key << " not found for device: " << label << std::endl;
  }
  return deviceConf[key];
}

////////////////////
// General private
////////////////////

bool EquipConf::autoConfigure()
{
  //check for missing configuration
  //

  // version field required
  if (not m_hardwareConfig.contains("version")) {
    std::cerr << "mandatory field 'version' missing from input configuration." << std::endl;
    return false;
  }
  // check and store if autoconfiguration is enabled
  bool autoconfigure(false);
  if (m_hardwareConfig.contains("options")) {
    if (m_hardwareConfig["options"].contains("autoconfigure")) {
      autoconfigure = m_hardwareConfig["options"]["autoconfigure"];
    }
  } 
  m_hardwareConfig["options"]["autoconfigure"] = autoconfigure;
  // check hardware section exists
  if (not m_hardwareConfig.contains("hardware")) {
    std::cerr << "mandatory field 'hardware' missing from input configuration." << std::endl;
    return false;
  }
  // check mandatory device properties and transform if needed
  for (auto& hw : m_hardwareConfig["hardware"].items()) {
    //check hw type
    if (not hw.value().contains("hw-type")) {
      std::cerr << "Missing required hardware type for: " << hw.key()
                << ". Ignoring" << std::endl;
      continue;
    }
    std::string tmp_toLower = hw.value()["hw-type"];
    std::transform(tmp_toLower.begin(), tmp_toLower.end(), tmp_toLower.begin(), ::tolower);
    hw.value()["tw-type"] = tmp_toLower;
  }
  
  // loop over hardware and auto-configure it, if requested
  //
  bool anyFailure=false;  
  if (m_hardwareConfig["options"]["autoconfigure"]) {      
    for (auto& hw : m_hardwareConfig["hardware"]) {
      if (hw["hw-type"] == "ps") {
        //call specific PS auto-configuration      
        anyFailure = anyFailure or autoConfigurePS(hw);
      } else {
        anyFailure = true;
        std::cerr << "Unrecognized device type (" << hw["hw-type"]
                  << ") for device: " << hw["label"] << std::endl;
        continue;
      }
      if (anyFailure) continue;
    }
  } // autoconfiguration
  
  return (not anyFailure);
}

////////////////////
// Power-Supply
////////////////////

bool EquipConf::autoConfigurePS(json device)
{
  //if port is missing, scan usb first
  //... @TODO: device discovery

  std::cerr << "Autoconfiguration of PowerSupply requested. Not yet implemented." << std::endl;
  
  return false;
}

std::shared_ptr<IPowerSupply> EquipConf::getPowerSupply(const std::string& name)
{
  //first check if an object with the same name/type is already available (was already instantiated)
  if (m_listPowerSupply.find(name) != m_listPowerSupply.end()) {
    return m_listPowerSupply[name];
  }

  //Oterwise, create the object
  //check first if hardware configuration is available
  json reqPSConf = getDeviceConf(name);
  if (reqPSConf.empty()) {
    std::cerr << "Requested device not found in input configuration file: " << name << std::endl;
    return nullptr;
  }
  if (reqPSConf["hw-type"] != "PS") {
    std::cerr << "Requested power supply device has wrong hw-model field in configuration." << name << ", model = " << reqPSConf["hw-type"] << std::endl;
    return nullptr;    
  }

  //setup device
  std::shared_ptr<IPowerSupply> ps = EquipRegistry::createPowerSupply(reqPSConf["hw-model"], name);

  //configure already the PS
  ps->setConfiguration(reqPSConf);

  return ps;
}
