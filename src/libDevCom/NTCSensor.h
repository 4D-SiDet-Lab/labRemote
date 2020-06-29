#ifndef NTCSENSOR_H
#define NTCSENSOR_H

#include <string>
#include <cstdint>

#include "ClimateSensor.h"
#include "TextSerialCom.h"
#include "ADCDevComuino.h"

class NTCSensor : public ClimateSensor
{
public:
  NTCSensor(std::string device_port, uint8_t pin, float refTemp, float Rref, float Bntc, float Rdiv);
  ~NTCSensor();

  void init();
  void reset();
  void read();

  float temperature() const;
  float humidity() const;
  float pressure() const;

private:
  std::shared_ptr<TextSerialCom> m_com;
  ADCDevComuino m_devcom;
  float m_refTemp;
  float m_Rref;
  float m_Bntc;
  float m_Rdiv;
  uint8_t m_pin;
  bool m_initialized;
  float m_temperature;

  float raw_to_C(float volt);
};

#endif // NTCSENSOR_H
