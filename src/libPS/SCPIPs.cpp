#include "SCPIPs.h"

#include <algorithm>
#include <thread>

#include "Logger.h"

//Register power supply
#include "PowerSupplyRegistry.h"
REGISTER_POWERSUPPLY(SCPIPs)

SCPIPs::SCPIPs(const std::string& name, std::vector<std::string> models,  unsigned maxChannels) :
IPowerSupply(name, models), m_maxChannels(maxChannels)
{ }

<<<<<<< HEAD:src/libPS/AgilentPs.cpp
bool AgilentPs::ping()
=======
void SCPIPs::connect()
{
  if (m_config["communication"]["protocol"] == "usb")
    {
      connect_usb(m_config["communication"]["port"]);

      std::string result= identify(); 
      if (result.empty())
	{
	  logger(logERROR) << "Failed communication with the PS";
	  throw std::runtime_error("Failed communication with the PS");
	}
    }
  else
    {
      logger(logERROR) << "Unknown communication protocol for hardware " << m_name << ": " << m_config["communication"]["protocol"];
      throw std::runtime_error("Unknown communication protocol for hardware " + m_name + ": " + m_config["communication"]["protocol"].get<std::string>());
    }
}

void SCPIPs::connect_usb(const std::string& dev)
>>>>>>> creating SCPIPs class and migrating PS that use that language to inherit from that class:src/libPS/SCPIPs.cpp
{
  std::string result = m_com->sendreceive("*IDN?");
  return !result.empty();
}

void SCPIPs::reset()
{
  m_com->send("OUTPUT OFF");
  m_com->send("*RST");
  m_com->send("TRIGGER:SOURCE IMM");
  m_com->send("VOLT:PROT MAX");
  m_com->send("SYST:BEEP:STAT OFF");//disable beep

  if(!ping())
    throw std::runtime_error("No communication after reset.");
}

std::string SCPIPs::identify()
{
  std::string idn=m_com->sendreceive("*IDN?");
  return idn;
}

void SCPIPs::turnOn(unsigned channel)
{
  setChannel(channel);
  m_com->send("OUTPUT ON");
}

void SCPIPs::turnOff(unsigned channel)
{
  setChannel(channel);
  m_com->send("OUTPUT OFF");
}

void SCPIPs::setChannel(unsigned channel)
{
  if(m_maxChannels>0)
    { // In-range channel check
      if(channel>m_maxChannels)
	throw std::runtime_error("Invalid channel: "+std::to_string(channel));
    }

  if(m_maxChannels==1) return; // No need to change channel

  m_com->send("INST:NSEL " + std::to_string(channel));
}

void SCPIPs::setCurrentLevel(double cur, unsigned channel)
{
  setChannel(channel);
  m_com->send("CURRENT " + std::to_string(cur));
}

double SCPIPs::getCurrentLevel(unsigned channel)
{
  setChannel(channel);
  return std::stod(m_com->sendreceive("CURRENT?"));
}

void SCPIPs::setCurrentProtect(double maxcur, unsigned channel)
{
  setChannel(channel);
  m_com->send("CURRENT " + std::to_string(maxcur));
}

double SCPIPs::getCurrentProtect(unsigned channel)
{
  return getCurrentLevel();
}

double SCPIPs::measureCurrent(unsigned channel)
{
  setChannel(channel);
  return std::stod(m_com->sendreceive("MEAS:CURR?"));
}

void SCPIPs::setVoltageLevel(double volt, unsigned channel)
{
  setChannel(channel);
  m_com->send("VOLTAGE " + std::to_string(volt));
}

double SCPIPs::getVoltageLevel(unsigned channel)
{
  setChannel(channel);
  return std::stod(m_com->sendreceive("VOLTAGE?"));
}

void SCPIPs::setVoltageProtect(double maxvolt, unsigned channel)
{
  setChannel(channel);
  m_com->send("VOLTAGE " + std::to_string(maxvolt));
}

double SCPIPs::getVoltageProtect(unsigned channel)
{
  return getVoltageLevel();
}

double SCPIPs::measureVoltage(unsigned channel)
{
  setChannel(channel);
  return std::stod(m_com->sendreceive("MEAS:VOLT?"));
}

void SCPIPs::beepOff()
{
<<<<<<< HEAD:src/libPS/AgilentPs.cpp
  m_com->send("SYST:BEEP:STAT OFF"); // disable beep
=======
  send("SYST:BEEP:STAT OFF"); // disable beep
}

void SCPIPs::send(const std::string& cmd)
{
  m_com->write("++addr " + std::to_string(m_config["communication"]["gpib_addr"].get<uint32_t>()) + "\n\r");
  logger(logDEBUG2) << __PRETTY_FUNCTION__ << " -> Sending: " << cmd;
  m_com->write(cmd+"\n\r");
  std::this_thread::sleep_for(std::chrono::milliseconds(m_wait));
}

std::string SCPIPs::receive(const std::string& cmd)
{
  m_com->write("++addr " + std::to_string(m_config["communication"]["gpib_addr"].get<uint32_t>()) + "\n\r");
  logger(logDEBUG2) << __PRETTY_FUNCTION__ << " -> Sending: " << cmd;
  m_com->write(cmd+"\n\r");
  m_com->write("++read eoi\n\r");
  std::this_thread::sleep_for(std::chrono::milliseconds(m_wait));
  std::string buf;
  m_com->read(buf);
  logger(logDEBUG2) << __PRETTY_FUNCTION__ << " -> Received: " << buf;
  return buf;
>>>>>>> creating SCPIPs class and migrating PS that use that language to inherit from that class:src/libPS/SCPIPs.cpp
}
