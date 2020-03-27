#ifndef KEITHLEY24XX_H
#define KEITHLEY24XX_H

// ####################
// Keithley Source Meter
// Author: Timon Heim
// Date: Aug 2017
// Notes: Assuming Prologix GPIB to USB
// ###################

#include <chrono>
#include <iomanip>
#include <memory>
#include <string>
#include <sstream>

#include "IPowerSupply.h"

#include "SerialCom.h"

/**
 * Implementation for the Keithley 2410 power supply. Other
 * Keithley 24xx power supplies might be supported too, but have
 * not been checked.
 */
class Keithley24XX : public IPowerSupply
{
public:
  Keithley24XX(const std::string& name);
  ~Keithley24XX();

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

  /**
   * Convert number to scientific notation
   *
   * \param a_value number to convert
   * \param n number of digitcs after the decimal
   *
   * \return x.xxxxxxEyy
   */
  template <typename T>
  std::string to_string_with_precision(const T a_value, const int n = 6)
  {
    std::ostringstream out;
    out << std::setprecision(n) << a_value;
    return out.str();
  }
};

#endif

