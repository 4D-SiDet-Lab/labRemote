#include "DataSinkConf.h"

#include <iostream>
#include <fstream>
#include <algorithm>
#include <string>

#include "Logger.h"

#include "DataSinkRegistry.h"

using json = nlohmann::json;

////////////////////
// Configuration
////////////////////

DataSinkConf::DataSinkConf()
{ }

DataSinkConf::~DataSinkConf()
{ }

DataSinkConf::DataSinkConf(const std::string& hardwareConfigFile)
{
  setHardwareConfig(hardwareConfigFile);
}

DataSinkConf::DataSinkConf(const json& hardwareConfig)
{
  setHardwareConfig(hardwareConfig);
}

void DataSinkConf::setHardwareConfig(const std::string& hardwareConfigFile)
{
  //load JSON object from file
  std::ifstream i(hardwareConfigFile);
  i >> m_hardwareConfig;
}

void DataSinkConf::setHardwareConfig(const json& hardwareConfig)
{
  //store JSON config file
  m_hardwareConfig = hardwareConfig;
}

json DataSinkConf::getDataSinkConf(const std::string& label)
{
  for (const auto& hw : m_hardwareConfig["datasinks"].items())
    {
      //check label 
      if (hw.key() == label) return hw.value();
    }
  return json();
}


////////////////////
// General private
////////////////////

std::shared_ptr<IDataSink> DataSinkConf::getDataSink(const std::string& name)
{
  //first check if an object with the same name/type is already available (was already instantiated)
  if (m_listDataSink.find(name) != m_listDataSink.end())
    return m_listDataSink[name];

  //Otherwise, create the object
  //check first if hardware configuration is available
  
  json reqSinkConf = getDataSinkConf(name);
  if (reqSinkConf.empty())
    {
      logger(logWARNING) << "Requested datasink not found in input configuration file: " << name;
      return nullptr;
    }

  //setup device
  std::shared_ptr<IDataSink> ds = EquipRegistry::createDataSink(reqSinkConf["sinktype"], name);

  // configure and initialize
  ds->setConfiguration(reqSinkConf);
  ds->init();

  return ds;
}
