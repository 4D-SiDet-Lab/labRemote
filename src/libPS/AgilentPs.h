#ifndef AGILENTPS_H
#define AGILENTPS_H

// ####################
// Agilent/Keysight Power supply
// Author: Timon Heim
// Date: Feb 2017
// Notes: Assuming Prologix GPIB to USB
// ###################

#include <chrono>
#include <memory>
#include <string>

#include "IPowerSupply.h"

#include "SerialCom.h"

/**
 * Implementation for the E3631 and E3644 Agilent/Keysight
 * power supplier. Others might be supported too, but have
 * not been checked.
 *
 * Using numerical channel mapping from the power supply
 * operations:
 *  P6V  -> 1
 *  P25V -> 2
 *  M25V -> 3
 */
class AgilentPs : public IPowerSupply
{
public:
  AgilentPs(const std::string& name);
  ~AgilentPs();

  virtual void connect();

  virtual void reset();

  virtual void checkCompatibilityList();

  virtual void turnOn(unsigned channel);
  virtual void turnOff(unsigned channel);

  virtual double getCurrent(unsigned channel = 0);
  virtual double getVoltage(unsigned channel = 0);

  virtual void setCurrent(double cur, unsigned channel = 0);        
  virtual void setVoltage(double volt, unsigned channel = 0);        

  virtual void setVoltageProtect(double maxvolt , unsigned channel = 0 );
  virtual void setCurrentProtect(double maxcur  , unsigned channel = 0 );

  // extra functionality
  void beepOff();

public:
  void connect_usb(const std::string& dev);

private:        
  std::unique_ptr<SerialCom> m_com=nullptr;

  void send(const std::string& cmd);
  std::string receive(const std::string& cmd);

  std::chrono::milliseconds m_wait{200};
};

#endif

