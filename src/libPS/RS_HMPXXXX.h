#ifndef RS_HMPXXXX_H
#define RS_HMPXXXX_H

#include <iostream>
#include <string>
#include <thread>
#include <chrono>
#include <memory>

#include "IPowerSupply.h"

#include "SerialCom.h"

/*
  Supports the ROHDE&SWARZ HMP4040 Power Supply.
  Others in the HMP series (HMP2020, HMP2030, HMP4030 
  and HMP4040) might be also supported, but have not 
  been tested.

  Programmers Manual:
    https://cdn.rohde-schwarz.com/pws/dl_downloads/dl_common_library/dl_manuals/gb_1/h/hmp_serie/HMP_SCPI_ProgrammersManual_en_01.pdf
*/
class RS_HMPXXXX : public IPowerSupply
{
public:
  RS_HMPXXXX(const std::string& name);
  ~RS_HMPXXXX();

  virtual void connect();

  virtual void reset();

  virtual void checkCompatibilityList();

  virtual void turnOn(unsigned channel);
  virtual void turnOff(unsigned channel);

  virtual double getCurrent(unsigned channel);
  virtual double getVoltage(unsigned channel);

  virtual double getSettingCurrent(unsigned channel);
  virtual double getSettingVoltage(unsigned channel);

  virtual void setCurrent(double cur, unsigned channel);        
  virtual void setVoltage(double volt, unsigned channel);        

  virtual void setVoltageProtect(double maxvolt, unsigned channel);
  virtual void setCurrentProtect(double maxcur, unsigned channel);

public:
  void connect_usb(const std::string& dev);
        
private:        
  std::unique_ptr<SerialCom> m_com=nullptr;

  void send(const std::string& cmd);
  std::string receive(const std::string& cmd);

  std::chrono::milliseconds m_wait{200};
};

#endif

