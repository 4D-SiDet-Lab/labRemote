#ifndef HIH4000_H
#define HIH4000_H

#include "ClimateSensor.h"
#include "TextSerialCom.h"
#include "ADCDevice.h"

//! \brief An implementation of 'ClimateSensor' for reading an HIH4000 sensor
/**
 * Measures humidity using a HIH4000 sensor connected to one of the analog pins
 * on an Arduino via an ADC intereface.
 * humiditry requires temperature connection: according sensor has to be provided
 * HIH4000 specs: https://sensing.honeywell.com/HIH-4000-001-humidity-sensors
 */

class HIH4000: public ClimateSensor
{
public:
  /**
   * \param chan The channel number of the analog channel connected to the Pt
   * \param dev The ADCDevice for interfacing with the Adruino or similar - should be calibrated
   *        to return measured voltage as 0...100% of the operational voltage
   */
  HIH4000(uint8_t chan, std::shared_ptr<ADCDevice> dev, std::shared_ptr<ClimateSensor> tempSens);
  virtual ~HIH4000();

  virtual void init();
  virtual void reset();
  virtual void read();

  virtual float temperature() const;
  virtual float humidity() const;
  virtual float pressure() const;

private:
  //! Interface with the Arduino via the ADC protocol
  std::shared_ptr<ADCDevice> m_adcdev;
  //! The channel of the ADC connected to the Pt
  uint8_t m_chan;
  //! The temperature recorded in the last reading (defaults to -273.15)
  float m_temperature = -273.15;
  //! The humidity recorded in the last reading (defaults to 0)
  float m_humidity = 0.;
  //! ref. to the temperature sensor from which temp. correction is derived
  std::shared_ptr<ClimateSensor> m_tempSens;
};

#endif // HIH4000_H
