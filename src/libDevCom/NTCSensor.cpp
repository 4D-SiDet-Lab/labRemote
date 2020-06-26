#include "NTCSensor.h"

#include "NotSupportedException.h"

NTCSensor::NTCSensor(std::string device_port, uint8_t pin, double V=5.0, double R=10000)
  : m_com(std::make_shared<TextSerialCom>(device_port, B9600)), m_temperature(-273.15), 
    m_devcom(new ADCDevComuino(V,m_com)), m_pin(pin), m_V(V), m_R(R), m_initialized(false)
{ }

NTCSensor::~NTCSensor()
{ }

void NTCSensor::init()
{
  m_com.setTermination("\r\n");
  m_com.init();
  m_initialized=true;
}

void NTCSensor::reset()
{ }

void NTCSensor::read()
{
  if(m_initialized)
    m_temperature=m_devcom.read(m_pin);
}

float NTCSensor::temperature()
{
  return m_temperature;
}

float NTCSensor::humidity()
{
  throw NotSupportedException("Humidity not supported for NTC");
}

float NTCSensor::pressure()
{
  throw NotSupportedException("Pressure not supported for NTC");
}
