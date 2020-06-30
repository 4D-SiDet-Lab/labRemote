#include "NTCSensor.h"

#include "NotSupportedException.h"

#include <cmath>

NTCSensor::NTCSensor(std::string device_port, uint8_t pin, float refTemp=298.15, 
  float Rref=10000.0, float Bntc=3435.0, float Rdiv=10000.0)
  : m_com(std::make_shared<TextSerialCom>(device_port, B9600)), m_temperature(-273.15), 
    m_devcom(1024,m_com), m_pin(pin), m_refTemp(refTemp), m_Rref(Rref), 
    m_Bntc(Bntc), m_Rdiv(Rdiv), m_initialized(false)
{ }

NTCSensor::~NTCSensor()
{ }

void NTCSensor::init()
{
  m_com->setTermination("\r\n");
  //m_com->setTimeout(3);
  m_com->init();
  m_initialized=true;
}

void NTCSensor::reset()
{ }

void NTCSensor::read()
{
  if(m_initialized) {
    m_temperature=raw_to_C(m_devcom.read(m_pin));
  }
  else {
    //TODO: Throw error
  }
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
  return m_Bntc*m_refTemp/(m_refTemp*std::log((m_Rdiv*(1024-raw)/raw)/m_Rref)+m_Bntc) - 273.15;
}
