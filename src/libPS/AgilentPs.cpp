#include "AgilentPs.h"

#include <algorithm>
#include <thread>

#include "Logger.h"

//Register power supply
#include "PowerSupplyRegistry.h"
REGISTER_POWERSUPPLY(AgilentPs)

AgilentPs::AgilentPs(const std::string& name, std::vector<std::string> models,  unsigned maxChannels) :
IPowerSupply(name, models), m_maxChannels(maxChannels)
{ }

bool AgilentPs::ping()
{
  std::string result = m_com->sendreceive("*IDN?");
  return !result.empty();
}

void AgilentPs::reset()
{
  m_com->send("OUTPUT OFF");
  m_com->send("*RST");
  m_com->send("TRIGGER:SOURCE IMM");
  m_com->send("VOLT:PROT MAX");
  m_com->send("SYST:BEEP:STAT OFF");//disable beep

  if(!ping())
    throw std::runtime_error("No communication after reset.");
}

std::string AgilentPs::identify()
{
  std::string idn=m_com->sendreceive("*IDN?");
  return idn;
}

void AgilentPs::turnOn(unsigned channel)
{
  setChannel(channel);
  m_com->send("OUTPUT ON");
}

void AgilentPs::turnOff(unsigned channel)
{
  setChannel(channel);
  m_com->send("OUTPUT OFF");
}

void AgilentPs::setChannel(unsigned channel)
{
  if(m_maxChannels>0)
    { // In-range channel check
      if(channel>m_maxChannels)
	throw std::runtime_error("Invalid channel: "+std::to_string(channel));
    }

  if(m_maxChannels==1) return; // No need to change channel

  m_com->send("INST:NSEL " + std::to_string(channel));
}

void AgilentPs::setCurrentLevel(double cur, unsigned channel)
{
  setChannel(channel);
  m_com->send("CURRENT " + std::to_string(cur));
}

double AgilentPs::getCurrentLevel(unsigned channel)
{
  setChannel(channel);
  return std::stod(m_com->sendreceive("CURRENT?"));
}

void AgilentPs::setCurrentProtect(double maxcur, unsigned channel)
{
  setChannel(channel);
  m_com->send("CURRENT " + std::to_string(maxcur));
}

double AgilentPs::getCurrentProtect(unsigned channel)
{
  return getCurrentLevel();
}

double AgilentPs::measureCurrent(unsigned channel)
{
  setChannel(channel);
  return std::stod(m_com->sendreceive("MEAS:CURR?"));
}

void AgilentPs::setVoltageLevel(double volt, unsigned channel)
{
  setChannel(channel);
  m_com->send("VOLTAGE " + std::to_string(volt));
}

double AgilentPs::getVoltageLevel(unsigned channel)
{
  setChannel(channel);
  return std::stod(m_com->sendreceive("VOLTAGE?"));
}

void AgilentPs::setVoltageProtect(double maxvolt, unsigned channel)
{
  setChannel(channel);
  m_com->send("VOLTAGE " + std::to_string(maxvolt));
}

double AgilentPs::getVoltageProtect(unsigned channel)
{
  return getVoltageLevel();
}

double AgilentPs::measureVoltage(unsigned channel)
{
  setChannel(channel);
  return std::stod(m_com->sendreceive("MEAS:VOLT?"));
}

void AgilentPs::beepOff()
{
  m_com->send("SYST:BEEP:STAT OFF"); // disable beep
}
