#include "RS_HMPXXXX.h"

#include <algorithm>
#include <thread>

#include "Logger.h"

//Register power supply
#include "PowerSupplyRegistry.h"
REGISTER_POWERSUPPLY(RS_HMPXXXX)

RS_HMPXXXX::RS_HMPXXXX(const std::string& name) :
IPowerSupply(name, {"HMP4040"})
{ }

bool RS_HMPXXXX::ping()
{
  std::string result = m_com->sendreceive("*IDN?");
  return !result.empty();
}

void RS_HMPXXXX::reset()
{
  m_com->send("*RST");

  if(!ping())
    throw std::runtime_error("No communication after reset.");
}

std::string RS_HMPXXXX::identify()
{
  std::string idn=m_com->sendreceive("*idn?");
  return idn;
}

void RS_HMPXXXX::turnOn(unsigned channel)
{
  m_com->send("INST:NSEL " + std::to_string(channel));
  m_com->send("OUTPUT ON");
}

void RS_HMPXXXX::turnOff(unsigned channel)
{
  m_com->send("INST:NSEL " + std::to_string(channel));
  m_com->send("OUTPUT OFF");
}

void RS_HMPXXXX::setCurrentLevel(double curr, unsigned channel)
{
  setCurrentProtect(curr, channel);
}

double RS_HMPXXXX::getCurrentLevel(unsigned channel)
{
  return std::stod(m_com->sendreceive("INST:NSEL " + std::to_string(channel) + "\n" + "CURR?"));
}

void RS_HMPXXXX::setCurrentProtect(double maxcur, unsigned channel)
{
  m_com->send("INST:NSEL " + std::to_string(channel));
  m_com->send("CURR "+ std::to_string(maxcur));
}

double RS_HMPXXXX::getCurrentProtect(unsigned channel)
{
  return getCurrentLevel(channel);
}

double RS_HMPXXXX::measureCurrent(unsigned channel)
{
  return std::stod(m_com->sendreceive("INST:NSEL " + std::to_string(channel) + "\n" + "MEAS:CURR?"));
}

void RS_HMPXXXX::setVoltageLevel(double volt, unsigned channel)
{
  m_com->send("INST:NSEL " + std::to_string(channel));
  m_com->send("VOLT "+ std::to_string(volt));
}

double RS_HMPXXXX::getVoltageLevel(unsigned channel)
{
  return std::stod(m_com->sendreceive("INST:NSEL " + std::to_string(channel) + "\n" + "VOLT?"));
}

void RS_HMPXXXX::setVoltageProtect(double maxvolt, unsigned channel)
{
  m_com->send("INST:NSEL " + std::to_string(channel));
  m_com->send("VOLT:PROT " + std::to_string(maxvolt));
}

double RS_HMPXXXX::getVoltageProtect(unsigned channel)
{
  return getVoltageLevel(channel);
}

double RS_HMPXXXX::measureVoltage(unsigned channel)
{
  return std::stod(m_com->sendreceive("INST:NSEL " + std::to_string(channel) + "\n" + "MEAS:VOLT?"));
}
