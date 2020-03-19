#ifndef SORENSENPS_H
#define SORENSENPS_H

// ####################
// Sorensen Power supply
// Author: Karol Krizka
// Date: April 2018
// Notes: Assuming Prologix GPIB to USB
// ###################

#include <chrono>
#include <memory>
#include <string>

#include "IPowerSupply.h"

#include "SerialCom.h"

/**
 * Implementation for the Sorensen XPF 60-20DP power supply. Other
 * Sorensen power supplies  might be supported too, but have
 * not been checked.
 */
class SorensenPs : public IPowerSupply
{
public:
  SorensenPs(const std::string& name);
  ~SorensenPs();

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

