#ifndef POWERSUPPLYCHANNEL_H
#define POWERSUPPLYCHANNEL_H

#include <nlohmann/json.hpp>
#include <string>

#include "IPowerSupply.h"

/** A single channel of a power supply.
 *
 * Represents a single channel of a physical, potentially multi-channel,
 * power supply (IPowerSupply).
 */
class PowerSupplyChannel {
 public:
    /** Create object corresponding to a single channel of a power supply.
     *
     * No commands are called here.
     *
     * @param name Name of the channel
     * @param ps Reference to the physical power supply
     * @param channel Channel number
     */
    PowerSupplyChannel(const std::string& name,
                       std::shared_ptr<IPowerSupply> ps, unsigned channel);

    /** Get name of channel
     * @return channel name
     */
    std::string getName() const;

    /** Get pointer to the underlaying physical power supply
     * @return power supply pointer
     */
    std::shared_ptr<IPowerSupply> getPowerSupply() const;

    /** Get physical channel in the power supply
     * @return channel number in the device
     */
    unsigned getChannel() const;

    /** Settings to set on program.
     *
     * Commands (keys) map to
     *  maxvoltage -> setVoltageProtect
     *  maxcurrent -> setCurrentProtect
     *  voltage -> setVoltageLevel
     *  current -> setCurrentLevel
     */
    void setProgram(const nlohmann::json& settings);

    /** Program the device according to the JSON configuration [optional] */
    void program();

    /** \name Power Supply Control
     * @{
     */

    /** Turn on power supply (channel)
     *
     * Warning: Not all power supplies support per-channel on/off control.
     */
    void turnOn(bool critical = true);

    /** Turn off power supply
     *
     * Warning: Not all power supplies support per-channel on/off control.
     */
    void turnOff();

    /** Check whether an output channel is enabled.
     *
     * Warning: Not all power supplies support per-channel on/off check.
     */
    bool isOn();

    /** @} */

    /** \name Current Control and Measurement
     * @{
     */

    /** \brief Ramp current of PS
     *
     * Slowly changes the current level via every second at `rate`
     * until `cur` is reached. The number of steps is determined
     * by initial current measurement.
     *
     * @param cur current [A]
     * @param rate absolute rate of current change [A/s]
     */
    void rampCurrentLevel(double cur, double rate, bool critical = true);

    /** Set current of PS
     * @param cur current [A]
     */
    void setCurrentLevel(double cur, bool critical = true);

    /** Get current of PS
     * @return current level [A]
     */
    double getCurrentLevel();

    /** Set current protection
     * @param cur maximum current [A]
     */
    void setCurrentProtect(double cur, bool critical = true);

    /** \brief Get current protection [optional]
     * @return current, convert to [A]
     */
    double getCurrentProtect();

    /** Measure current of PS
     * @return current, convert to [A]
     */
    double measureCurrent();

    /** @} */

    /** \name Voltage Control and Measurement
     * @{
     */

    /** \brief Ramp voltage of PS
     *
     * Slowly changes the voltage level via every second at `rate`
     * until `volt` is reached. The number of steps is determined
     * by initial voltage measurement.
     *
     * @param volt voltage [V]
     * @param rate absolute rate of voltage change [V/s]
     */
    void rampVoltageLevel(double volt, double rate, bool critical = true);

    /** Set voltage of PS
     * @param volt voltage [V]
     */
    void setVoltageLevel(double volt, bool critical = true);

    /** Get voltage level of PS
     * @return voltage level [V]
     */
    double getVoltageLevel();

    /** Set voltage protection [optional]
     * @param volt maximum voltage [V]
     */
    void setVoltageProtect(double volt, bool critical = true);

    /** \brief Get voltage protection of PS.
     * @return voltage, convert to [V]
     */
    double getVoltageProtect();

    /** Measure voltage of PS.
     * @return voltage, convert to [V]
     */
    double measureVoltage();

    /** @} */

 private:
    /** Store name of the channel */
    std::string m_name;

    /** Program to apply on program() */
    nlohmann::json m_program;

    /** Reference to the physical power supply */
    std::shared_ptr<IPowerSupply> m_ps = nullptr;

    /** Channel number */
    unsigned m_channel;
};

#endif  // POWERSUPPLYCHANNEL_H
