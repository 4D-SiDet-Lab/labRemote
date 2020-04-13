#include "IPowerSupply.h"

#include <iostream>
#include <stdexcept>
#include "Logger.h"

IPowerSupply::IPowerSupply(const std::string& name)
{
  m_name = name;
}

void IPowerSupply::setConfiguration(const nlohmann::json& config)
{  
  m_config = config;
}

const nlohmann::json& IPowerSupply::getConfiguration() const
{
  return m_config;
}

void IPowerSupply::connect(const nlohmann::json& config)
{  
  setConfiguration(config); 
  return connect();
}

void IPowerSupply::checkCompatibilityList()
{
  if (m_name == "Bk16XXPs"){
    logger(logWARNING)<<"No checkCompatibilityList function can be implemented for Bk16kk PS. This implementation is valid only for 1687B and 1688B ";
    return;
  }

  // get model connected to the PS
  std::string idn = instance();

  // get list of models
  std::vector<std::string> models = IPowerSupply::getListOfModels();
  
  for(const std::string& model : models)
    {
      if(idn.find(model) != std::string::npos)
	return;
    }
  
  logger(logERROR)<< "Unknown power supply: " << idn;
  throw std::runtime_error("Unknown power supply: " + idn);

}

std::vector<std::string> IPowerSupply::getListOfModels()
{
  std::vector<std::string> models = {};
  
  std::string psName = m_name;
  if (m_config["hw-model"].size() > 0 ) psName = m_config["hw-model"];
 
  for (auto& ps: modelMap) {
    if ((ps.first).find(psName) != std::string::npos) models = ps.second;
  }

  return models;
}

std::string IPowerSupply::instance(){
  std::string idn = "";

  logger(logWARNING) << "instance() not implemented for this PS.";

  return idn;
}

void IPowerSupply::setCurrentProtect(double cur, unsigned channel)
{
  logger(logWARNING) << "setCurrentProtect() not implemented for this PS.";
}

double IPowerSupply::getCurrentProtect(unsigned channel)
{
  logger(logWARNING) << "getCurrentProtect() not implemented for this PS.";
  return 0;
}

void IPowerSupply::setVoltageProtect(double volt, unsigned channel)
{
  logger(logWARNING) << "setVoltageProtect() not implemented for this PS.";
}

double IPowerSupply::getVoltageProtect(unsigned channel)
{
  logger(logWARNING) << "getVoltageProtect() not implemented for this PS.";
  return 0;
}
