#ifndef HIH6130_H
#define HIH6130_H

#include <memory>

#include "ClimateSensor.h"
#include "I2CCom.h"

class HIH6130 : public ClimateSensor {
 public:
    HIH6130(std::shared_ptr<I2CCom> i2c);
    virtual ~HIH6130();

    virtual void init();
    virtual void reset();
    virtual void read();

    virtual uint8_t status() const;
    virtual float temperature() const;
    virtual float humidity() const;
    virtual float pressure() const;

 private:
    std::shared_ptr<I2CCom> m_i2c;

    uint8_t m_status;
    float m_temperature;
    float m_humidity;
};

#endif  // HIH6130_H
