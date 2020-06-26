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
  NTCSensor(std:string device_port, uint8_t pin, double V, double R);
  virtual ~NTCSensor();

  virtual void init();
  virtual void reset();
  virtual void read();

  virtual float temperature();
  virtual float humidity();
  virtual float pressure();

private:
  std::shared_ptr<TextSerialCom> m_com;
  ACDDevComuino m_devcom;
  double m_V;
  double m_R;
  uint8_t m_pin;
  bool m_initialized;
  float m_temperature;
};

#endif // NTCSENSOR_H
