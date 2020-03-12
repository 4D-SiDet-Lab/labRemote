#ifndef RIGOLDP832_H
#define RIGOLDP832_H

// ####################
// Rigol DP832 Source Meter
// Author: Timon Heim
// Date: April 2018
// Notes: USB
// ###################

#include <iostream>
#include <string>
#include <thread>
#include <chrono>
#include <memory>

#include "IPowerSupply.h"

#include "SerialCom.h"

class RigolDP832 : public IPowerSupply
{
public:
  RigolDP832(const std::string& name);
  ~RigolDP832();

  virtual void connect();

  virtual void reset();

  virtual void checkCompatibilityList();

  virtual void turnOn(unsigned channel);
  virtual void turnOff(unsigned channel);

  virtual double getCurrent(unsigned channel = 0);
  virtual double getVoltage(unsigned channel = 0);

  virtual void setCurrent(double cur, unsigned channel = 0);        
  virtual void setVoltage(double volt, unsigned channel = 0);        

  virtual void setVoltageProtect(double maxvolt , unsigned channel );
  virtual void setCurrentProtect(double maxcur  , unsigned channel );

public:
  void connect_usb(const std::string& dev);
        
private:        
  std::unique_ptr<SerialCom> m_com=nullptr;

  void send(const std::string& cmd);
  std::string receive(const std::string& cmd);

  std::chrono::milliseconds m_wait{200};
};

#endif

