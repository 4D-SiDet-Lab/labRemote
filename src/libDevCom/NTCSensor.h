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
  NTCSensor(uint8_t pin, std::shared_ptr<TextSerialCom> com, float refTemp, float Rref, float Bntc, float Rdiv, float V);
  ~NTCSensor();

  void init();
  void reset();
  void read();

  float temperature() const;
  float humidity() const;
  float pressure() const;

private:
  ADCDevComuino m_devcom;
  float m_refTemp;
  float m_Rref;
  float m_Bntc;
  float m_Rdiv;
  float m_V;
  uint8_t m_pin;
  float m_temperature;

  float raw_to_C(float volt);
};

#endif // NTCSENSOR_H
