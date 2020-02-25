#include "RigolDP832.h"
#include "Logger.h"
#include <stdlib.h>

//Register power supply
#include "PowerSupplyRegistry.h"
REGISTER_POWERSUPPLY(RigolDP832)


RigolDP832::RigolDP832(std::string name) :
  IPowerSupply(name)
{
}

RigolDP832::~RigolDP832()
{
    delete m_com;
}

bool RigolDP832::connect()  
{
  if (m_config["communication"]["protocol"] == "usb") {
    connect_usb(m_config["communication"]["port"]);
    return true;
  }

  std::cerr << "Unknown communication protocol for hardware " << m_name << ": " << m_config["communication"]["protocol"] << std::endl;
  return false;
}

bool RigolDP832::connect_usb(std::string dev)
{
  m_com = nullptr;
  m_com = new SerialCom(dev);
  return (m_com != nullptr);
}

bool RigolDP832::initialize()
{
  //m_com->write("++auto 0\n\r");
  //m_com->write("USB0::0x1AB1::0x0E11::DP8C192903403::INSTR \n\r");
  //this->send(":MONI:STOP OUTOFF,OFF");
  this->send("*RST");
  //this->send(":SYSTem:BEEPer:IMMediate"); //beep
  //this->send(":SYSTEM:REMOTE");
  std::string result=this->receive("*IDN?");
  //std::cout<<result<<std::endl;
  //this->send(":TRIGGER:COUNT 1");
  //this->send(":FORMAT:ELEMENTS TIME,VOLT,CURR");
  return (not (result.empty()));
}

bool RigolDP832::turnOn(unsigned channel) {
  return this->send(":OUTP CH" + std::to_string(channel) + ",ON");
}

bool RigolDP832::turnOff(unsigned channel) {
  return this->send(":OUTP CH" + std::to_string(channel) + ",OFF");
}

std::string RigolDP832::getVoltageStr(int channel) {
  return this->receive(":MEAS? CH" + std::to_string(channel));
}

std::string RigolDP832::getCurrentStr(int channel) {
  return this->receive(":MEAS:CURR? CH" + std::to_string(channel));
}

bool RigolDP832::setVoltageCurrent(unsigned channel, float volt, float cur) {
  return this->send(":APPL CH" + std::to_string(channel) + ", " + std::to_string(volt) + ", " + std::to_string(cur));
}

bool RigolDP832::setVoltage(double volt, int channel)
{
  //TODO
  return this->send("");
}

bool RigolDP832::setCurrent(double cur, int channel)
{
  //TODO
  return this->send("");
}


bool RigolDP832::send(std::string cmd) {
    logger(logDEBUG2) << __PRETTY_FUNCTION__ << " -> Sending: " << cmd;
    //cmd += "\n\r";
    m_com->write(cmd);
    std::this_thread::sleep_for(std::chrono::milliseconds(m_wait));
    return true;
}

std::string RigolDP832::receive(std::string cmd) {
    logger(logDEBUG2) << __PRETTY_FUNCTION__ << " -> Sending: " << cmd;
    //cmd += "\n\r";
    m_com->write(cmd);
    std::this_thread::sleep_for(std::chrono::milliseconds(m_wait));
    std::string buf;
    m_com->read(buf);
    logger(logDEBUG2) << __PRETTY_FUNCTION__ << " -> Received: " << buf;
    return buf;
}



