#ifndef NTCSENSOR_H
#define NTCSENSOR_H

#include <string>
#include <cstdint>

#include "ClimateSensor.h"
#include "TextSerialCom.h"
#include "ADCDevComuino.h"

//! \brief An implementation of 'ClimateSensor' for reading an NTC sensor
/**
 * Measures temperature using an NTC connected to one of the analog pins
 * on an Arduino via an ADC intereface.
 */
class NTCSensor : public ClimateSensor
{
public:
  /**
   * \param pin The pin number of the analog pin connected to the NTC
   * \param com The TextSerialCom for interfacing with the Adruino
   * \param refTemp The temperature at which the NTC's resistance is 
   *   given (in degrees Kelvin)
   * \param Rref The NTC's resistance at temperature refTemp
   * \param Bntc The B value of the NTC
   * \param Rdiv The resistance of the resistor in the voltage divider
   * \param V The total voltage across the voltage divider circuit
   *   (the NTC and the resistor)
   */
  NTCSensor(uint8_t pin, std::shared_ptr<TextSerialCom> com, float refTemp, float Rref, float Bntc, float Rdiv, float V);
  virtual ~NTCSensor();

  //! Does nothing (requried to implement ClimateSensor)
  virtual void init();
  //! Does nothing (required to implement ClimateSensor)
  virtual void reset();
  //! Reads the temperature from the NTC and stores it in m_temperature
  virtual void read();

  //! Returns the temperature (in Celsius) from the most recent reading
  //  (defaults to -273.15)
  virtual float temperature() const;
  //! Throws a Not Supported exception (required to implement ClimateSensor)
  virtual float humidity() const;
  //! Throws a Not Supported exception (required to implement ClimateSensor
  virtual float pressure() const;

private:
  //! Interface with the Arduino via the ADC protocol
  ADCDevComuino m_devcom;
  //! The temperature at which the NTC's resistance is given (in Kelvin)
  float m_refTemp;
  //! The resistance of the NTC at temperature m_refTemp
  float m_Rref;
  //! The B value of the NTC
  float m_Bntc;
  //! The resistance of the resistor in the voltage divider circuit
  float m_Rdiv;
  //! The total voltage across the voltage divider (the NTC and the resistor)
  float m_V;
  //! The pin on the Arduino connected to the NTC
  uint8_t m_pin;
  //! The temperature recorded in the last reading (defaults to -273.15)
  float m_temperature;

  //! Converts from the raw readout of the Arduino pin to temperature in Celsius
  float raw_to_C(float volt);
};

#endif // NTCSENSOR_H
