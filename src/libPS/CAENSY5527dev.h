#ifndef CAENSY5527DEV_H
#define CAENSY5527DEV_H

#include <chrono>
#include <iomanip>
#include <memory>
#include <sstream>
#include <string>
#include <vector>

/** \brief CAEN SY5527
 *
 * Implementation for the CAEN SY5527 power system.
 *
 * [Programming
 * Manual](https://www.caen.it/products/caen-hv-wrapper-library/)
 *
 */
class CAENSY5527dev {
 public:
    CAENSY5527dev();
    ~CAENSY5527dev() { log_out(); }

    //! CAENSY5527dev specific hardware configuration
    /**
     *
     */
    void setConfiguration(std::string ip_address_, std::string username_,
                          std::string password_);

    /** \name Communication
     * @{
     */

    bool ping();
    bool init();

    std::string identify();

    /** @} */

    /** \name Power Supply Control
     * @{
     */

    void reset();
    void clearAlarm();
    std::vector<unsigned short> getSerNumList();
    void setSlot(unsigned short idx_, bool isHV_ = false);
    void turnOn(unsigned channel);
    void turnOff(unsigned channel);
    bool isOn(unsigned channel);

    void setCurrentLevel(double cur, unsigned channel = 0);
    double getCurrentLevel(unsigned channel = 0);
    void setCurrentProtect(double maxcur, unsigned channel = 0);
    double getCurrentProtect(unsigned channel = 0);
    double measureCurrent(unsigned channel = 0);

    void setVoltageLevel(double volt, unsigned channel = 0);
    double getVoltageLevel(unsigned channel = 0);
    void setVoltageProtect(double maxvolt, unsigned channel = 0);
    double getVoltageProtect(unsigned channel = 0);
    void setVoltageUnder(double minvolt, unsigned channel = 0);
    double getVoltageUnder(unsigned channel = 0);
    double measureVoltage(unsigned channel = 0);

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
