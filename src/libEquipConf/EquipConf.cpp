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

EquipConf::EquipConf(const json& hardwareConfig)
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

bool EquipConf::setHardwareConfig(const json& hardwareConfig)
{
  //store JSON config file
  m_hardwareConfig = hardwareConfig;
  //determine missing parameters, if any and requested
  return autoConfigure(); 
}

json EquipConf::getDeviceConf(const std::string& label)
{
  for (const auto& hw : m_hardwareConfig["devices"].items()) {
    //check label 
    if (hw.key() == label) return hw.value();
  }
  return json();
}

json EquipConf::getChannelConf(const std::string& label)
{
  for (const auto& ch : m_hardwareConfig["channels"].items()) {
    //check label 
    if (ch.key() == label) return ch.value();
  }
  return json();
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

  //
  // Extract devices
  //

  // check hardware section exists
  if (not m_hardwareConfig.contains("devices")) {
    std::cerr << "mandatory field 'hardware' missing from input configuration." << std::endl;
    return false;
  }
  // check mandatory device properties and transform if needed
  for (auto& hw : m_hardwareConfig["devices"].items()) {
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
    for (auto& hw : m_hardwareConfig["devices"]) {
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

  //
  // Extract channels
  //
  if (m_hardwareConfig.contains("channels"))
    { // check channels section exists

      // check mandatory device properties and transform if needed
      for (auto& ch : m_hardwareConfig["channels"].items())
	{
	  //check hw-type
	  if (not ch.value().contains("hw-type")) {
	    std::cerr << "Missing required hw-type for: " << ch.key()
		      << ". Ignoring" << std::endl;
	    continue;
	  }	  
	  //check power-supply
	  if (not ch.value().contains("device")) {
	    std::cerr << "Missing required device for: " << ch.key()
		      << ". Ignoring" << std::endl;
	    continue;
	  }
	  //check channel
	  if (not ch.value().contains("channel")) {
	    std::cerr << "Missing required channel for: " << ch.key()
		      << ". Ignoring" << std::endl;
	    continue;
	  }
	}
    }
  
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

  //Otherwise, create the object
  //check first if hardware configuration is available
  json reqPSConf = getDeviceConf(name);
  if (reqPSConf.empty()) {
    std::cerr << "Requested device not found in input configuration file: " << name << std::endl;
    return nullptr;
  }
  if (reqPSConf["hw-type"] != "PS") {
    std::cerr << "Requested power supply device has wrong hw-type field in configuration." << name << ", type = " << reqPSConf["hw-type"] << std::endl;
    return nullptr;    
  }

  //setup device
  std::shared_ptr<IPowerSupply> ps = EquipRegistry::createPowerSupply(reqPSConf["hw-model"], name);

  //configure already the PS
  ps->setConfiguration(reqPSConf);

  // connect and check
  ps->connect();
  ps->checkCompatibilityList();

  return ps;
}

std::shared_ptr<PowerSupplyChannel> EquipConf::getPowerSupplyChannel(const std::string& name)
{
  //first check if an object with the same name/type is already available (was already instantiated)
  if (m_listPowerSupplyChannel.find(name) != m_listPowerSupplyChannel.end())
    return m_listPowerSupplyChannel[name];

  //Otherwise, create the object
  //check first if hardware configuration is available
  json reqChConf = getChannelConf(name);
  if (reqChConf.empty())
    {
      std::cerr << "Requested channel not found in input configuration file: " << name << std::endl;
      return nullptr;
    }

  if (reqChConf["hw-type"] != "PS")
    {
      std::cerr << "Requested power supply channel has wrong hw-type field in configuration." << name << ", type = " << reqChConf["hw-type"] << std::endl;
      return nullptr;
    }

  // Get physical power supply
  std::shared_ptr<IPowerSupply> ps = getPowerSupply(reqChConf["device"]);
  if(ps==nullptr)
    {
      std::cerr << "Cannot fetch requested power supply: " <<  reqChConf["device"] << std::endl;
      return nullptr;
    }    

  // Other settings
  unsigned ch = reqChConf["channel"];

  // Create!
  std::shared_ptr<PowerSupplyChannel> theChannel = std::make_shared<PowerSupplyChannel>(name, ps, ch);

  //configure already the PS
  if(reqChConf.contains("program"))
    theChannel->setProgram(reqChConf["program"]);

  return theChannel;
}
