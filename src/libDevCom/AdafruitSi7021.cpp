#include "AdafruitSi7021.h"
#include "Logger.h"

#include <unistd.h>
#include <math.h>

#include "NotSupportedException.h"
#include "ChecksumException.h"

AdafruitSi7021::AdafruitSi7021(std::shared_ptr<I2CCom> i2c)
  : m_i2c(i2c)
{ }

AdafruitSi7021::~AdafruitSi7021()
{ }

void AdafruitSi7021::init()
{

  //Read user register
  m_i2c->write_reg8(0xE7);
  uint8_t user_register = m_i2c->read_reg8();
  uint8_t res = user_register;
  
  if (res!= 0x3A){
    printf("Configuration is different from the desired 0x3A: %x\n", res);
  }
  


 }

void AdafruitSi7021::reset()
{ }

void AdafruitSi7021::read()
{
  
  m_i2c->write_reg8(0xF5);
  uint32_t humidity_data = m_i2c->read_reg24();

  // Parse the data
  uint16_t humidata=(humidity_data   >> 8) & 0xffff;
  m_humidity = humidata;
  m_humidity *= 125;
  m_humidity /= 65536;
  m_humidity -= 6;
  logger (logDEBUG3) << __PRETTY_FUNCTION__ <<"Raw humidity data< "<< humidata<<" Humidity value: "<<m_humidity;
  

  m_i2c->write_reg8(0xE0);
  uint32_t temperature_data = m_i2c->read_reg24();

  uint16_t tempdata=(temperature_data>> 8) & 0xffff;
  
  m_temperature = tempdata;
  m_temperature *= 175.72;
  m_temperature /= 65536;
  m_temperature -= 46.85;
  logger (logDEBUG3) << __PRETTY_FUNCTION__ <<"  Raw temp data "<< tempdata<<" Temperature value: "<<m_temperature; 
}

uint AdafruitSi7021::status() const
{ return m_status; }

float AdafruitSi7021::temperature() const
{return m_temperature; }

float AdafruitSi7021::humidity() const
{ return m_humidity; }

float AdafruitSi7021::pressure() const
{ throw NotSupportedException("AdafruitSi7021 does not have a pressure sensor"); return 0; }
