#ifndef CAENSY5527COM_H
#define CAENSY5527COM_H

#include <chrono>
#include <iomanip>
#include <memory>
#include <sstream>
#include <string>

#include "IPowerSupply.h"

/** \brief CAEN SY5527
 *
 * wrapper for CAEN SY5527 power supply communication
 * write command into a device file
 * and wait for another process to execute the command and give the result
 * This will solve the traffic conflict issue
 * Command format: ip_address num_serial random_uniq_command_id command_string
 * isHV where command string should be something like "setCurrentLevel(1.0, 1)"
 * any result will be appended to the end of this line
 *
 */
class CAENSY5527com : public IPowerSupply {
 public:
    CAENSY5527com(const std::string &name);
    ~CAENSY5527com() {}

    //! CAENSY5527com specific hardware configuration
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

    /**
     * wrapper to put command into txt file and read back the result
     * \param command command to send, like "ping()"
     *
     * \return if read_double is true, return the actual value (converted into
     * string); otherwise, return a meaningful string
     */
    std::string sendCommand_try(std::string command);
    std::string sendCommand(std::string command);

    // variables to find the power supply channel:
    // ip address, serial number, slot number
    std::string ip_address = "128.3.2.161";
    std::string name = "LV";
    unsigned short idx_slot = 0;
    unsigned short num_serial = 250;
    bool isHV = false;
};

#endif
