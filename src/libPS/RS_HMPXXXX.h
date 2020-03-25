#ifndef RS_HMP4040_H
#define RS_HMP4040_H

/*
  Supports ROHDE&SWARZ HMP series Power Supply
    (HMP2020, HMP2030, HMP4030 and HMP4040)
  Programmers Manual:
    https://cdn.rohde-schwarz.com/pws/dl_downloads/dl_common_library/dl_manuals/gb_1/h/hmp_serie/HMP_SCPI_ProgrammersManual_en_01.pdf
*/

#include <iostream>
#include <string>
#include <thread>
#include <chrono>
#include <memory>

#include "IPowerSupply.h"

#include "SerialCom.h"

class RS_HMP4040 : public IPowerSupply
{
public:
  RS_HMP4040(const std::string& name);
  ~RS_HMP4040();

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

