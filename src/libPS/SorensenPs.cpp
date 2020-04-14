#include "SorensenPs.h"

#include <algorithm>
#include <thread>

#include "Logger.h"

//Register power supply
#include "PowerSupplyRegistry.h"
REGISTER_POWERSUPPLY(SorensenPs)

SorensenPs::SorensenPs(const std::string& name) :
IPowerSupply(name, {"60-20DP"})
{ }

SorensenPs::~SorensenPs()
{ }

void SorensenPs::connect()
{
  if (m_config["communication"]["protocol"] == "usb")
    {
      connect_usb(m_config["communication"]["port"]);

      std::string result=identify();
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

void SorensenPs::connect_usb(const std::string& dev)
{
  m_com.reset(new SerialCom(dev));
  m_com->write("++auto 0\n\r");
}

void SorensenPs::reset()
{
  send("OPALL 0");
  send("*RST");

  std::string result=identify();
  if(result.empty())
    throw std::runtime_error("No communication after reset.");
}

std::string SorensenPs::identify()
{
  std::string idn=this->receive("*IDN?");
  return idn;
}

void SorensenPs::turnOn(unsigned channel)
{
  if(channel!=1 && channel!=2)
    throw std::runtime_error("Invalid channel: "+std::to_string(channel));
  
  send("OP"+std::to_string(channel)+" 1");
}

void SorensenPs::turnOff(unsigned channel)
{
  if(channel!=1 && channel!=2)
    throw std::runtime_error("Invalid channel: "+std::to_string(channel));
  
  send("OP"+std::to_string(channel)+" 0");
}

double SorensenPs::getVoltage(unsigned channel)
{
  if(channel!=1 && channel!=2)
    throw std::runtime_error("Invalid channel: "+std::to_string(channel));

  return std::stod(receive("V" + std::to_string(channel) + "O?").substr(0,5));
}

double SorensenPs::getCurrent(unsigned channel)
{
  if(channel!=1 && channel!=2 && channel!=3)
    throw std::runtime_error("Invalid channel: "+std::to_string(channel));

  return std::stod(receive("I" + std::to_string(channel) + "O?").substr(0,5));
}

void SorensenPs::setVoltage(double volt, unsigned channel)
{
  if(channel!=1 && channel!=2)
    throw std::runtime_error("Invalid channel: "+std::to_string(channel));

  send("V" + std::to_string(channel)+" "+std::to_string(volt));
}

void SorensenPs::setCurrent(double cur, unsigned channel)
{
  if(channel!=1 && channel!=2)
    throw std::runtime_error("Invalid channel: "+std::to_string(channel));

  send("I" + std::to_string(channel)+" "+std::to_string(cur));
}

void SorensenPs::setVoltageProtect(double maxvolt, unsigned channel)
{
  setVoltage(maxvolt, channel);
}

void SorensenPs::setCurrentProtect(double maxcur, unsigned channel)
{
  setCurrent(maxcur, channel);
}

void SorensenPs::send(const std::string& cmd)
{
  m_com->write("++addr " + std::to_string(m_config["communication"]["gpib_addr"].get<uint32_t>()) + "\n\r");
  logger(logDEBUG2) << __PRETTY_FUNCTION__ << " -> Sending: " << cmd;
  m_com->write(cmd+"\n\r");
  std::this_thread::sleep_for(std::chrono::milliseconds(m_wait));
}

std::string SorensenPs::receive(const std::string& cmd)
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
