#ifndef DT803xPs_H
#define DT803xPs_H

#include <chrono>
#include <memory>
#include <string>

#include "IPowerSupply.h"
#include "LXICom.h"

//! \brief Base implementation for the CAEN DT54xx power supplies
/**
 * CAEN DT54xx USB High Voltage Power Supplies.
 *
 * [Programming Manual](https://www.caen.it/products/dt5472/)
 *
 * This class implements the command set from the programming manual. It
 * contains a few configurable checks (ie: polarity) that are specific to
 * a given variation of the DT54xx power supplies. There are sub-classes
 * that correctly configure the checks. It is recommended that the user
 * only uses those (ie: `DT54xxNPs` for the negative output variation).
 *
 * The implementation also performs auto-ranging for the current monitor. See
 * the `setCurrentProtect` method for how this is achieved.
 *
 * *Warning:* The DT54xx power supplies are quite slow when updating the
 * monitoring information. Tests show that monitoring information is updated
 * roughly every 1s.
 */
class DT803xPs : public IPowerSupply {
 public:
    /**
     * Interpretation of status bits.
     * The value is the bitmask to select the bit in status() return value.
     */
    enum Status {
        On = (1 << 0),           // 1 : ON 0 : OFF
        RampingUp = (1 << 1),    // 1 : Channel Ramping UP
        RampingDown = (1 << 2),  // 1 : Channel Ramping DOWN
        OVC = (1 << 3),          // 1 : Over current
        OVV = (1 << 4),          // 1 : Over voltage
        UNV = (1 << 5),          // 1 : Under voltage
        Trip = (1 << 6),         // 1 : VOUT in MAXV protection
        MAXV = (1 << 7),         // 1 : Current generator
        OVT = (1 << 9),          // 1 : Over temperature
        Disabled = (1 << 12),    // 1 : Ch disabled
        Kill = (1 << 10),        // 1 : Ch in KILL
        Interlock = (1 << 11),   // 1 : Ch in INTERLOCK
        CalError = (1 << 13)     // 1 : Calibration Error
    };

    /**
     * Polarity of the power supply output
     */
    enum Polarity { Positive, Negative };

    /**
     * Range of the current monitor
     */
    enum IMonRange { High, Low };

    //! \brief Constructor that configures checks for a specific collection of
    //! models
    /**
     * @param name `IPowerSupply` instance name
     * @param models List of supported model names (see
     * `IPowerSupply::checkCompatibilityList`)
     * @param output The output voltage is negative
     * @param imaxl Maximum current [A] for low IMon range
     */
    DT803xPs(const std::string& name,
             const std::vector<std::string>& models = {},
             Polarity output = Polarity::Positive,
             bool configurablePolarity = false, double imaxl = 105e-6,
             unsigned m_maxChannels = 1);
    ~DT803xPs() = default;

    /** \name Communication
     * @{
     */

    virtual bool ping();

    virtual std::string identify();

    /**
     * In addition to the standard model check from `IPowerSupply`, this also
     * checks that the `output` setting is correct.
     */
    virtual void checkCompatibilityList();

    /** @} */

    /** \name Power Supply Control
     * @{
     */

    virtual void reset();

    /** \brief Turn on power supply
     *
     * Block until power supply finishes ramping.
     *
     * @param channel channel, if any
     */
    virtual void turnOn(unsigned channel, bool critical = true);

    virtual bool isOn(unsigned channel);
    virtual bool isOVC(unsigned channel);
    virtual bool isKilled(unsigned channel);
    virtual bool isRamping(unsigned channel);
    virtual std::vector<bool> getAllChannelsOVCStatus();   // rely on m_status
    virtual std::vector<bool> getAllChannelsKillStatus();  // rely on m_status
    virtual std::vector<bool> getAllChannelsRampStatus();  // rely on m_status
    virtual double readRUP(unsigned channel);
    virtual void setRUP(double value, unsigned channel);
    virtual double readRDWN(unsigned channel);
    virtual void setRDWN(double value, unsigned channel);

    /** \brief Turn off power supply
     *
     * Block until power supply finishes rampdown.
     * @param channel channel, if any
     */
    virtual void turnOff(unsigned channel);

    /** @} */

    /** \name Current Control and Measurement
     * @{
     */

    /**
     * Calls `setCurrentProtect` with `cur` as the maximum level.
     */
    virtual void setCurrentLevel(double cur, unsigned channel = 1,
                                 bool critical = true);
    virtual double getCurrentLevel(unsigned channel = 1);
    virtual std::vector<double> getCurrentLevelAll();

    //! \brief Set current protection
    /**
     * The current monitor range is also automatically set to match up
     * with the maximum current (`maxcur`). If `maxcur` is below the maximum
     * of the low IMon range (`imaxl`, see constructor), then low Imon range
     * is used. Otherwise the high IMon range is used.
     *
     * @param maxcur maximum current (absolute value) [A]
     * @param channel channel (if any)
     */
    virtual void setCurrentProtect(double maxcur, unsigned channel = 1,
                                   bool critical = true);

    //! \brief Get current protection
    /**
     * @param channel channel (if any)
     * @return maximum current (absolute value) [A]
     */
    virtual double getCurrentProtect(unsigned channel = 1);
    virtual double measureCurrent(unsigned channel = 1);
    virtual std::vector<double> measureCurrentAll();

    /** @} */

    /** \name Voltage Control and Measurement
     * @{
     */

    //! \brief Set output voltage level.
    /**
     * For the N-type power supplies, the voltage level should be
     * specified as negative. This function uses the `output`
     * property to validate the input.
     *
     * @param volt voltage [V]
     * @param channel channel (if any)
     */
    virtual void setVoltageLevel(double volt, unsigned channel = 1,
                                 bool critical = true);
    virtual double getVoltageLevel(unsigned channel = 1);
    virtual std::vector<double> getVoltageLevelAll();
    virtual void rampVoltageLevel(double volt, double rate, unsigned channel);

    //! \brief Set voltage protection
    /**
     * @param maxvolt maximum voltage (absolute value) [V]
     * @param channel channel (if any)
     */
    virtual void setVoltageProtect(double maxvolt, unsigned channel = 1,
                                   bool critical = true);

    //! \brief Get voltage protection
    /**
     * @param channel channel (if any)
     * @return maximum voltage (absolute value) [V]
     */
    virtual double getVoltageProtect(unsigned channel = 1);

    virtual double measureVoltage(unsigned channel = 1);
    virtual std::vector<double> measureVoltageAll();

    /** @} */

    /** \name Model-specific functionality
     * @{
     */

    /**
     * Return the status of the Power Supply.
     * Use with Status enum to interpret bits.
     *
     * @param channel Channel to query
     *
     * @return status bits
     */
    uint16_t status(unsigned channel = 1);

    /**
     * Fill m_status w/ the full status
     * of the Power Supply
     *
     */
    void fill_status();

    /**
     * Return the polarity of the power supply.
     *
     * @param channel Channel to query
     *
     * @return polarity of the channel
     */
    Polarity polarity(unsigned channel = 1);

    /**
     * Set the current monitoring range
     *
     * @param range to set
     */
    void setIMonRange(IMonRange range = Low, unsigned channel = 1,
                      bool critical = true);

    /**
     * Get the current monitoring range
     *
     * @return currently set range
     */
    IMonRange getIMonRange(unsigned channel = 1);

    //! \brief Wait for voltage ramp to complete
    /**
     * Monitors the status of the power supply every
     * second until the ramp up and down bits are zero.
     *
     * The monitoring starts by waiting for 1 second for
     * the status register to be updated.
     */
    void waitRamp(unsigned channel = 1);

    /**
     * Zero current calibration
     *
     */
    void turnOn_ZC(unsigned channel = 1);
    void turnOff_ZC(unsigned channel = 1);
    void run_ZC(unsigned channel = 1);

    /** @} */

 private:
    //! \brief Build a command string and parse the response
    /**
     * Throws an exception if any of the following errors are detected:
     * - no response
     * - returned CMD value is ERR
     *
     * @param cmd CMD value
     * @param par PAR value
     * @param value VAL value (if empty, not appended)
     *
     * @return The returned VAL value.
     */
    std::string command(const std::string& cmd, const std::string& par,
                        const std::string& value = "", bool critical = false);
    std::string command(unsigned channel, const std::string& cmd,
                        const std::string& par, const std::string& value = "",
                        bool critical = false);

    //! \brief Check that the input (voltage or current) has the right sign and
    //! convert to absolute
    /**
     * A `std::runtime_error` is thrown if a wrong sign is supplied, as
     * determine by the `m_output` setting.
     *
     * The conversion to absolute value is necessary for the power supplies
     * command protocol.
     *
     * @param `input` Input value to check and convert.
     *
     * @return Absolute value of `input`
     */
    double checkPolarity(double input);

    //! \brief Add correct sign to value measured by power supply
    /**
     * Adds the correct sign to a power supply measurement based on the polarity
     * of the model. Necessary as the communication protocol does not include
     * the sign.
     *
     * @param `value` Measured value as returned by the PS.
     *
     * @return `value` with correct sign based on polarity.
     */
    double convertPolarity(double value);

    //! \brief Specify whether power supply outputs a negative voltage (N vs P
    //! model)
    Polarity m_output = Polarity::Positive;

    //! \brief Specify maximum current [A] for low IMon range
    double m_imaxl = 105e-6;
    uint32_t m_maxChannels = 0;
    bool m_configPolarity;

    //! \ store status
    std::vector<uint16_t> m_status;
};

#endif  // DT54XXPS_H
