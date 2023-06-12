#ifndef Julabo_H
#define Julabo_H

#include <memory>
#include <stdexcept>
#include <string>

#include "IChiller.h"
#include "Logger.h"
#include "TextSerialCom.h"

//! \brief Object to interface with a Julabo series chiller
/**
 * The TextSerialCom passed to this object should already be
 * initialized, be set to the same baud rate as the chiller,
 * and have the termination set to "\r".
 *
 * # Example
 *
 * ```
 * std::shared_ptr<TextSerialCom> com =
 *   std::make_shared<TextSerialCom>("/dev/ttyUSB0",SerialCom::BaudRate::Baud4800);
 * com->setTermination("\r");
 * com->init();
 *
 * Julabo chiller;
 *
 * chiller.setCom(com);
 * chiller.init();
 * chiller.setSetTemperature(15.0);
 * ```
 *
 * The operator's manual for these chillers can be found at
 *  https://www.julabo.com/en-us/products/recirculating-coolers/fl-recirculating-coolers/fl1201
 */
class Julabo : public IChiller {
 public:
    /**
     * \param com The serial communication interface connected
     *   to the chiller
     */
    Julabo(const std::string& name);
    ~Julabo() = default;

    //! Initialize the serial communication channel
    void init();
    //! Turn the chiller on
    void turnOn();
    //! Turn the chiller off
    void turnOff();
    //! Set the target temperature of the chiller
    /**
     * \param temp The target temperature in Celsius
     */
    void setTargetTemperature(float temp);
    //! Return the temperature that the chiller is set to in Celsius
    float getTargetTemperature();
    //! Return the current temperature of the chiller in Celsius
    float measureTemperature();
    //! Get the status of the chiller
    /**
     * \return true if chiller is in "run" mode, and false if
     *   it's in "standby" mode
     */
    bool getStatus();

 private:
    //! True if conversion is necessary, false otherwise
    bool m_convert;

    //! Send a command to the chiller
    void command(const std::string& cmd);
};

#endif
