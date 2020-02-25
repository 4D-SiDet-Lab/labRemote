#include "IPowerSupply.h"

#include <iostream>

IPowerSupply::IPowerSupply(std::string name)
{
  m_name = name;
}

bool IPowerSupply::configure(nlohmann::json config)
{  
  m_config = config;
  return true;
}

nlohmann::json IPowerSupply::getConfiguration()
{
  return m_config;
}

bool IPowerSupply::connect(nlohmann::json config)
{  
  this->configure(config);
  return connect();
}

bool IPowerSupply::initialize()
{
  //@TODO: use logger instead!
  std::cout << "init() not implemented for this PS." << std::endl;
  return true;
}

bool IPowerSupply::setCurrentProtect(double cur, int channel)
{
  //@TODO: use logger instead!
  std::cout << "setCurrentProtect() not implemented for this PS." << std::endl;
  return false;
}

bool IPowerSupply::setVoltageProtect(double volt, int channel)
{
  //@TODO: use logger instead!
  std::cout << "setVoltageProtect() not implemented for this PS." << std::endl;
  return false;
}

float IPowerSupply::getCurrent(int channel)
{
  std::string i = getCurrentStr(channel);
  return atof(i.c_str());  
}

float IPowerSupply::getVoltage(int channel)
{
  std::string i = getVoltageStr(channel);
  return atof(i.c_str());  
}
