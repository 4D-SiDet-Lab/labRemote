#include "HIH4000.h"

#include "NotSupportedException.h"

#include <cmath>

HIH4000::HIH4000(uint8_t chan, std::shared_ptr<ADCDevice> dev, std::shared_ptr<ClimateSensor> tempSens)
  : m_adcdev(dev), m_tempSens(tempSens), m_chan(chan)
{ }

HIH4000::~HIH4000()
{ }

void HIH4000::init()
{ }

void HIH4000::reset()
{ }

void HIH4000::read()
{
  m_tempSens->read();
  m_temperature=m_tempSens->temperature();
  m_humidity = 0.;
  const uint navg = 5;
  for(uint i=0;i<navg;i++)
    m_humidity += (float)m_adcdev->read(m_chan);
  m_humidity/=(float)navg;
  // temperature correction
  m_humidity=(m_humidity-0.16)/0.0062/(1.0546-0.00216*m_temperature);
}

float HIH4000::temperature() const
{
  return m_temperature;
}

float HIH4000::humidity() const
{
  return m_humidity;
}

float HIH4000::pressure() const
{
  throw NotSupportedException("Pressure not supported for HIH4000");
  return 0;
}
