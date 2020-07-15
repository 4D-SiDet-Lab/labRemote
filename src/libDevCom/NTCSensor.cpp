#include "NTCSensor.h"

#include "NotSupportedException.h"

#include <cmath>

NTCSensor::NTCSensor(uint8_t pin, std::shared_ptr<TextSerialCom> com, float refTemp=298.15, 
  float Rref=10000.0, float Bntc=3435.0, float Rdiv=10000.0, float V=5.0)
  : m_temperature(-273.15), m_devcom(1024,com), m_pin(pin), m_refTemp(refTemp), 
    m_Rref(Rref), m_Bntc(Bntc), m_Rdiv(Rdiv), m_V(V)
{ }

NTCSensor::~NTCSensor()
{ }

void NTCSensor::init()
{ }

void NTCSensor::reset()
{ }

void NTCSensor::read()
{
  m_temperature=raw_to_C(m_devcom.read(m_pin));
}

float NTCSensor::temperature() const
{
  return m_temperature;
}

float NTCSensor::humidity() const
{
  throw NotSupportedException("Humidity not supported for NTC");
  return 0;
}

float NTCSensor::pressure() const
{
  throw NotSupportedException("Pressure not supported for NTC");
  return 0;
}

float NTCSensor::raw_to_C(float raw)
{
  // If there is a reading error, return a default value
  if(raw>=1024*m_V/5.0) return -273.15;
  return m_Bntc*m_refTemp/(m_refTemp*std::log((m_Rdiv*(1024*m_V/5.0-raw)/raw)/m_Rref)+m_Bntc) - 273.15;
}
