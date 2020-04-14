#include "TTITSX1820PPs.h"

#include <algorithm>
#include <thread>

#include "Logger.h"

//Register power supply
#include "PowerSupplyRegistry.h"
REGISTER_POWERSUPPLY(TTITSX1820PPs)


TTITSX1820PPs::TTITSX1820PPs(const std::string& name) :
IPowerSupply(name, {"TSX1820P"})
{ }

TTITSX1820PPs::~TTITSX1820PPs()
{ }

void TTITSX1820PPs::connect()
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

void TTITSX1820PPs::connect_usb(const std::string& dev)
{
  m_com.reset(new SerialCom(dev));
  m_com->write("++auto 0\n\r");
}

void TTITSX1820PPs::reset()
{
  send("OPALL 0");
  send("*RST");

  std::string result=identify();
  if(result.empty())
    throw std::runtime_error("No communication after reset.");
}

std::string TTITSX1820PPs::identify()
{
  std::string idn=this->receive("*IDN?");
  return idn;
}

void TTITSX1820PPs::turnOn(unsigned channel)
{
  send("OP 1");
}

void TTITSX1820PPs::turnOff(unsigned channel)
{
  send("OP 0");
}

double TTITSX1820PPs::getVoltage(unsigned channel)
{
  return std::stod(receive("VO?").substr(0,5));
}

double TTITSX1820PPs::getCurrent(unsigned channel)
{
  return std::stod(receive("IO?").substr(0,5));
}

void TTITSX1820PPs::setVoltage(double volt, unsigned channel)
{
  send("V "+std::to_string(volt));
}

void TTITSX1820PPs::setCurrent(double cur, unsigned channel)
{
  send("I "+std::to_string(cur));
}

void TTITSX1820PPs::setVoltageProtect(double maxvolt, unsigned channel)
{
  setVoltage(maxvolt, channel);
}

void TTITSX1820PPs::setCurrentProtect(double maxcur, unsigned channel)
{
  setCurrent(maxcur, channel);
}

void TTITSX1820PPs::send(const std::string& cmd)
{
  m_com->write("++addr " + std::to_string(m_config["communication"]["gpib_addr"].get<uint32_t>()) + "\n\r");
  logger(logDEBUG2) << __PRETTY_FUNCTION__ << " -> Sending: " << cmd;
  m_com->write(cmd+"\n\r");
  std::this_thread::sleep_for(std::chrono::milliseconds(m_wait));
}

std::string TTITSX1820PPs::receive(const std::string& cmd)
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
