#ifndef BK16XXPS_H
#define BK16XXPS_H

#include <chrono>
#include <memory>
#include <string>

#include "IPowerSupply.h"
#include "SerialCom.h"

/** \brief BK 16xx
 *
 * Implementation for the BK 16xx power supply.
 *
 * [Progamming
 * Manual](https://bkpmedia.s3.amazonaws.com/downloads/programming_manuals/en-us/168xB_programming_manual.pdf)
 */
class Bk16XXPs : public IPowerSupply {
 public:
    Bk16XXPs(const std::string& name);
    ~Bk16XXPs() = default;

    /** \name Communication
     * @{
     */

    virtual bool ping();

    virtual void checkCompatibilityList();

    /** @} */

    /** \name Power Supply Control
     * @{
     */

    virtual void reset();
    virtual std::string identify();
    virtual void turnOn(unsigned channel, bool critical = true);
    virtual void turnOff(unsigned channel);

    /** @} */

    /** \name Current Control and Measurement
     * @{
     */
    virtual void setCurrentLevel(double cur, unsigned channel = 0,
                                 bool critical = true);
    virtual double getCurrentLevel(unsigned channel = 0);
    virtual void setCurrentProtect(double maxcur, unsigned channel = 0,
                                   bool critical = true);
    virtual double getCurrentProtect(unsigned channel = 0);
    virtual double measureCurrent(unsigned channel = 0);

    /** @} */
    /** \name Voltage Control and Measurement
     * @{
     */

    virtual void setVoltageLevel(double volt, unsigned channel = 0,
                                 bool critical = true);
    virtual double getVoltageLevel(unsigned channel = 0);
    virtual void setVoltageProtect(double maxvolt, unsigned channel = 0,
                                   bool critical = true);
    virtual double getVoltageProtect(unsigned channel = 0);
    virtual double measureVoltage(unsigned channel = 0);

    /** @} */

 private:
    /**
     * Sends a command and receives until the `OK` is seen.
     *
     * The returned data is further split by the `\r` character to
     * separate lines that typically indicate individual values. The
     * `OK` is included as the last entry in the list.
     *
     * \param cmd Commmand to send
     *
     * \return Power supply response split at `\r`.
     */
    std::vector<std::string> command(const std::string& cmd,
                                     bool critical = false);
};

#endif
