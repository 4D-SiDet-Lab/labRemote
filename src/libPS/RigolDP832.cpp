#include "RigolDP832.h"

#include <algorithm>
#include <thread>

#include "Logger.h"

//Register power supply
#include "PowerSupplyRegistry.h"
REGISTER_POWERSUPPLY(RigolDP832)


RigolDP832::RigolDP832(const std::string& name) :
IPowerSupply(name, {"DP832"})
{ }

bool RigolDP832::ping()
{
  std::string result = m_com->sendreceive("*IDN?");
  return !result.empty();
}

void RigolDP832::reset()
{
  m_com->send("*RST");

  if(!ping())
    throw std::runtime_error("No communication after reset.");
}

std::string RigolDP832::identify()
{
  std::string idn=m_com->sendreceive("*idn?");
  return idn;
}

void RigolDP832::turnOn(unsigned channel)
{
  if(channel<1 || 3<channel)
    throw std::runtime_error("Invalid channel: "+std::to_string(channel));

  m_com->send(":OUTP CH" + std::to_string(channel) + ",ON");
}

void RigolDP832::turnOff(unsigned channel)
{
  if(channel<1 || 3<channel)
    throw std::runtime_error("Invalid channel: "+std::to_string(channel));
  
  m_com->send(":OUTP CH" + std::to_string(channel) + ",OFF");
}

void RigolDP832::setCurrentLevel(double cur, unsigned channel)
{
  if(channel<1 || 3<channel)
    throw std::runtime_error("Invalid channel: "+std::to_string(channel));
  
  m_com->send(":SOUR"+std::to_string(channel)+":CURR "+ std::to_string(cur));
}

double RigolDP832::getCurrentLevel(unsigned channel)
{
  if(channel<1 || 3<channel)
    throw std::runtime_error("Invalid channel: "+std::to_string(channel));

  return std::stod(m_com->sendreceive(":SOUR"+std::to_string(channel)+":CURR?"));
}

void RigolDP832::setCurrentProtect(double maxcur, unsigned channel)
{
  if(channel<1 || 3<channel)
    throw std::runtime_error("Invalid channel: "+std::to_string(channel));
  
  m_com->send(":SOUR"+std::to_string(channel)+":CURR:PROT " + std::to_string(maxcur));
}

double RigolDP832::getCurrentProtect(unsigned channel)
{
  if(channel<1 || 3<channel)
    throw std::runtime_error("Invalid channel: "+std::to_string(channel));

  return std::stod(m_com->sendreceive(":SOUR"+std::to_string(channel)+":CURR:PROT?"));
}

double RigolDP832::measureCurrent(unsigned channel)
{
  if(channel<1 || 3<channel)
    throw std::runtime_error("Invalid channel: "+std::to_string(channel));
    
  return std::stod(m_com->sendreceive(":MEAS:CURR? CH" + std::to_string(channel)));
}

void RigolDP832::setVoltageLevel(double volt, unsigned channel)
{
  if(channel<1 || 3<channel)
    throw std::runtime_error("Invalid channel: "+std::to_string(channel));

  m_com->send(":SOUR"+std::to_string(channel)+":VOLT "+ std::to_string(volt));
}

double RigolDP832::getVoltageLevel(unsigned channel)
{
  if(channel<1 || 3<channel)
    throw std::runtime_error("Invalid channel: "+std::to_string(channel));

  return std::stod(m_com->sendreceive(":SOUR"+std::to_string(channel)+":VOLT?"));  
}

void RigolDP832::setVoltageProtect(double maxvolt, unsigned channel)
{
  if(channel<1 || 3<channel)
    throw std::runtime_error("Invalid channel: "+std::to_string(channel));

  m_com->send(":SOUR"+std::to_string(channel)+":VOLT:PROT " + std::to_string(maxvolt));
}

double RigolDP832::getVoltageProtect(unsigned channel)
{
  if(channel<1 || 3<channel)
    throw std::runtime_error("Invalid channel: "+std::to_string(channel));

  return std::stod(m_com->sendreceive(":SOUR"+std::to_string(channel)+":VOLT:PROT?"));  
}

double RigolDP832::measureVoltage(unsigned channel)
{
  if(channel<1 || 3<channel)
    throw std::runtime_error("Invalid channel: "+std::to_string(channel));

  return std::stod(m_com->sendreceive(":MEAS? CH" + std::to_string(channel)));
}
