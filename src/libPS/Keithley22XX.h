#ifndef KEITHLEY22XX_H
#define KEITHLEY22XX_H

// ####################
// Keithley Source Meter
// Author: Timon Heim
// Date: Aug 2017
// Notes: Assuming Prologix GPIB to USB
// ###################

#include <chrono>
#include <memory>
#include <string>

#include "IPowerSupply.h"

#include "SerialCom.h"

/**
 * Implementation for the Keithley 2231A power supply. Other
 * Keithley 22xx power supplies might be supported too, but have
 * not been checked.
 *
 * WARNING: 2231 has not been tested either.
 */
class Keithley22XX : public IPowerSupply
{
public:
  Keithley22XX(const std::string& name);
  ~Keithley22XX();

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

public:
  void connect_usb(const std::string& dev);

private:
  std::unique_ptr<SerialCom> m_com=nullptr;

  void send(const std::string& cmd);
  std::string receive(const std::string& cmd);

  std::chrono::milliseconds m_wait{200};
};

#endif

