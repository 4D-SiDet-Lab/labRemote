#ifndef CAENSY5527_H
#define CAENSY5527_H

#include <chrono>
#include <iomanip>
#include <memory>
#include <sstream>
#include <string>

#include "IPowerSupply.h"

/** \brief CAEN SY5527
 *
 * Implementation for the CAEN SY5527 power system.
 *
 * [Programming
 * Manual](https://www.caen.it/products/caen-hv-wrapper-library/)
 *
 */
class CAENSY5527 : public IPowerSupply {
 public:
    CAENSY5527(const std::string &name);
    ~CAENSY5527() { log_out(); }

    //! CAENSY5527 specific hardware configuration
    /**
     * Valid keys:
     *
     * @param config JSON configuration for the given power supply only
     */
    virtual void setConfiguration(const nlohmann::json &config);

    /** \name Communication
     * @{
     */

    virtual bool ping();

    virtual std::string identify();

    /** @} */

    /** \name Power Supply Control
     * @{
     */

    virtual void reset();
    virtual void turnOn(unsigned channel);
    virtual void turnOff(unsigned channel);
    virtual bool isOn(unsigned channel);

    virtual void setCurrentLevel(double cur, unsigned channel = 0);
    virtual double getCurrentLevel(unsigned channel = 0);
    virtual void setCurrentProtect(double maxcur, unsigned channel = 0);
    virtual double getCurrentProtect(unsigned channel = 0);
    virtual double measureCurrent(unsigned channel = 0);

    virtual void setVoltageLevel(double volt, unsigned channel = 0);
    virtual double getVoltageLevel(unsigned channel = 0);
    virtual void setVoltageProtect(double maxvolt, unsigned channel = 0);
    virtual double getVoltageProtect(unsigned channel = 0);
    virtual void setVoltageUnder(double minvolt, unsigned channel = 0);
    virtual double getVoltageUnder(unsigned channel = 0);
    virtual double measureVoltage(unsigned channel = 0);

    /** @} */

 private:
    /**
     * Convert number to scientific notation
     *
     * \param a_value number to convert
     * \param n number of digitcs after the decimal
     *
     * \return x.xxxxxxEyy
     */
    template <typename T>
    std::string to_string_with_precision(const T a_value, const int n = 6) {
        std::ostringstream out;
        out << std::setprecision(n) << a_value;
        return out.str();
    }

    // log out the system
    void log_out();
    // Handle used by most of CAENHVWrapper functions
    int handle = -1;

    // variables to find the power supply channel:
    // ip address, serial number, slot number
    std::string ip_address = "128.3.2.161";
    std::string name = "LV";
    std::string username = "admin";
    std::string password = "admin";
    unsigned short idx_slot = 0;
    unsigned short num_serial = 250;
    bool isHV = false;
};

#endif
