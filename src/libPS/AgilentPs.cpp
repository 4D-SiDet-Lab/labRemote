#include "AgilentPs.h"

#include <algorithm>
#include <thread>

#include "Logger.h"

//Register power supply
#include "PowerSupplyRegistry.h"
REGISTER_POWERSUPPLY(AgilentPs)

AgilentPs::AgilentPs(const std::string& name) :
IPowerSupply(name)
{ }

AgilentPs::~AgilentPs()
{ }

void AgilentPs::connect()  
{
  if (m_config["communication"]["protocol"] == "usb")
    {
      connect_usb(m_config["communication"]["port"]);

      std::string result=this->receive("*IDN?");
      if (result.empty())
	{
	  std::cerr << "Failed communication with the PS "<<result<<std::endl;
	  throw std::runtime_error("Failed communication with the PS");
	}
    }
  else
    {
      logger(logERROR) << "Unknown communication protocol for hardware " << m_name << ": " << m_config["communication"]["protocol"];
      throw std::runtime_error("Unknown communication protocol for hardware " + m_name + ": " + m_config["communication"]["protocol"].get<std::string>());
    }
}

void AgilentPs::connect_usb(const std::string& dev)
{
  m_com.reset(new SerialCom(dev));
  m_com->write("++auto 0\n\r");
}

void AgilentPs::reset()
{
  send("OUTPUT OFF");
  send("*RST");
  send("TRIGGER:SOURCE IMM");
  send("VOLT:PROT MAX");
  send("SYST:BEEP:STAT OFF");//disable beep

  std::string result=receive("*IDN?");
  if(result.empty())
    throw std::runtime_error("No communication after reset.");
}

void AgilentPs::checkCompatibilityList()
{

  // Check if the PS belong to the list of the support PS models
  std::string idn=this->receive("*IDN?");

  //Add here other version of support Keithley 24xx power supplies
  if(idn.find("E3631") == std::string::npos && idn.find("E3644A") == std::string::npos && idn.find("E3642A") == std::string::npos )
    {
      logger(logERROR)<< "Unknown power supply: " << idn;
      throw std::runtime_error("Unknown power supply: " + idn);
    }
}

void AgilentPs::turnOn(unsigned channel)
{
  send("OUTPUT ON");
}

void AgilentPs::turnOff(unsigned channel)
{
  send("OUTPUT OFF");
}

double AgilentPs::getVoltage(unsigned channel)
{
  if(channel!=1 && channel!=2 && channel!=3)
    throw std::runtime_error("Invalid channel: "+std::to_string(channel));

  send("INST:NSEL " + std::to_string(channel));
  return std::stod(receive("MEAS:VOLT?"));
}

double AgilentPs::getCurrent(unsigned channel)
{
  if(channel!=1 && channel!=2 && channel!=3)
    throw std::runtime_error("Invalid channel: "+std::to_string(channel));

  send("INST:NSEL " + std::to_string(channel));
  return std::stod(receive("MEAS:CURR?"));
}

void AgilentPs::setVoltage(double volt, unsigned channel)
{
  if(channel!=1 && channel!=2 && channel!=3)
    throw std::runtime_error("Invalid channel: "+std::to_string(channel));

  send("INST:NSEL " + std::to_string(channel));
  send("VOLTAGE " + std::to_string(volt));
}

void AgilentPs::setCurrent(double cur, unsigned channel)
{
  if(channel!=1 && channel!=2 && channel!=3)
    throw std::runtime_error("Invalid channel: "+std::to_string(channel));

  send("INST:NSEL " + std::to_string(channel));
  send("CURRENT " + std::to_string(cur));
}

void AgilentPs::setVoltageProtect(double maxvolt, unsigned channel)
{
  if(channel!=1 && channel!=2 && channel!=3)
    throw std::runtime_error("Invalid channel: "+std::to_string(channel));

  send("INST:NSEL " + std::to_string(channel));
  send("VOLTAGE " + std::to_string(maxvolt));
}

void AgilentPs::setCurrentProtect(double maxcur, unsigned channel)
{
  if(channel!=1 && channel!=2 && channel!=3)
    throw std::runtime_error("Invalid channel: "+std::to_string(channel));

  send("INST:NSEL " + std::to_string(channel));
  send("CURRENT " + std::to_string(maxcur));
}

void AgilentPs::send(const std::string& cmd)
{
  m_com->write("++addr " + std::to_string(m_config["communication"]["gpib_addr"].get<uint32_t>()) + "\n\r");
  logger(logDEBUG2) << __PRETTY_FUNCTION__ << " -> Sending: " << cmd;
  m_com->write(cmd+"\n\r");
  std::this_thread::sleep_for(std::chrono::milliseconds(m_wait));
}

std::string AgilentPs::receive(const std::string& cmd)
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
}

void AgilentPs::beepOff()
{
  send("SYST:BEEP:STAT OFF");//disable beep
}

