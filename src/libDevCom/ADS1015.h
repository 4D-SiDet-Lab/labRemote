#ifndef DEVCOM_ADS1015_H
#define DEVCOM_ADS1015_H

// std/stl
#include <memory>  // shared_ptr
#include <vector>

// labRemote
#include "ADCDevice.h"
class LinearCalibration;
class I2CCom;

/** \brief ADS1015: Low-power, I2C compatible 4-channel 12-bit ADC
 *
 * The `ADS1015` class provides a driver for the Texas Instruments low-power,
 * I2C compatible 4-channel 12-bit ADC. Support for single-shot ADC conversions
 * is supported across all four channels in single-ended measurement mode.
 * Support for differential measurements are supported in the following
 * configuration:
 *    - Across channel 0 and 1: channel 0 as AINP and channel 1 as AINN
 *    - Across channel 2 and 3: channel 2 as AINP and channel 3 as AINN
 *
 * [Datasheet](https://www.ti.com/lit/ds/symlink/ads1015.pdf?ts=1620233839779)
 */
class ADS1015 : public ADCDevice {
 public:
    //! \brief Gain values for the ADS1015 programmable gain amplifier
    enum class Gain { xTWOTHIRDS, xONE, xTWO, xFOUR, xEIGHT, xSIXTEEN };

    //! \brief Allowed convertible analog full scale ranges associated with each
    //! programmable gain
    enum class FullScaleRange {
        FSR_6_144,
        FSR_4_096,
        FSR_2_048,
        FSR_1_024,
        FSR_0_512,
        FSR_0_256
    };

    // clang-format off
    //! \brief ADS1015 constructor taking a fullscale range as input
    /**
     * \param fullscale_range The fullscale range that the ADS1015 should be
     * configured to use (internally configures the programmable gain associated
     * with the provided fullscale range).
     * \param com I2C communication device used for communication with the ADS1015
     */
    // clang-format on
    ADS1015(FullScaleRange fullscale_range, std::shared_ptr<I2CCom> com);

    // clang-format off
    //! \brief ADS1015 constructor taking a gain as input
    /**
     * \param gain A valid value of ADS1015::Gain (internally sets the fullscale
     * range associated with the gain).
     * \param com I2C communication device used for communication with the ADS1015
     */
    // clang-format on
    //! \brief ADS1015 constructor taking a gain as input
    ADS1015(Gain gain, std::shared_ptr<I2CCom> com);

    //! \brief Default destructor
    virtual ~ADS1015() = default;

    //! \brief Perform an ADC conversion on the default ADC channel
    virtual int32_t readCount();

    //! \brief Perform an ADC conversion on a specified ADC channel
    /**
     * \param channel The ADC channel to measure from
     */
    virtual int32_t readCount(uint8_t channel);

    //! \brief Perform ADC conversions on a set of ADC channels
    /**
     * \param channels The set of ADC channels to measure from
     * \param data The array to hold the set of measurements associated with the
     * measurement channels
     */
    virtual void readCount(const std::vector<uint8_t>& channels,
                           std::vector<int32_t>& data);

    // clang-format off
    //! \brief ADS1015 constructor taking a gain as input
    //! \brief Set the gain
    /**
     * \param gain A value of ADS1015::Gain
     *
     * The ADS1015 has a programmable gain amplifier at the input stage,
     * applied to the analog signals prior to the digitization stage.
     * Depending on the gain setting, the fullscale range of the ADC
     * changes. The fullscale range is the maximum analog value that saturates
     * the digital output of the ADC.
     *
     * This method internally converts the `gain` value to the ADS1015 fullscale
     * range associated with the gain setting and then calls
     * `ADS1015::setFullScaleRange`.
     */
    // clang-format on
    void setGain(Gain gain);

    // clang-format off
    //! \brief Set the ADS1015 fullscale range
    /**
     * \param range The value of the fullscale range. Must be associated with a
     * valid ADS1015::FullScaleRange.
     */
    // clang-format on
    void setFullScaleRange(FullScaleRange range);

    //! \brief Return the differential measurement with channel 0 as AINP and
    //! channel 1 as AINN
    int16_t readCountDifferentialP0N1();

    //! \brief Return the differential measurement with channel 2 as AINP and
    //! channel 3 as AINN
    int16_t readCountDifferentialP2N3();

    //! \brief Return the differential measurement between channel 0 (AINP) and
    //! channel 1 (AINN) converted to Volts
    double readDifferentialP0N1();

    //! \brief Return the differential measurement between channel 2 (AINP) and
    //! channel 3 (AINN) converted to Volts)
    double readDifferentialP2N3();

 private:
    void init(FullScaleRange full_scale_range, std::shared_ptr<I2CCom> com);

    enum class Address : uint16_t {
        POINTER_CONVERT = 0x00,
        POINTER_CONFIG = 0x01,
        POINTER_LOWTHRESH = 0x02,
        POINTER_HITHRESH = 0x03
    };

    enum class Config : uint16_t {
        CONFIG_OS_NO = 0x8000,
        CONFIG_OS_SINGLE = 0x8000,
        CONFIG_OS_READY = 0x0000,
        CONFIG_OS_NOTREADY = 0x8000,
        CONFIG_MODE_CONT = 0x0000,
        CONFIG_MODE_SINGLE = 0x0100,
        CONFIG_MUX_SINGLE_0 = 0x4000,
        CONFIG_MUX_SINGLE_1 = 0x5000,
        CONFIG_MUX_SINGLE_2 = 0x6000,
        CONFIG_MUX_SINGLE_3 = 0x7000,
        CONFIG_MUX_DIFF_P0_N1 = 0x0000,
        CONFIG_MUX_DIFF_P0_N3 = 0x1000,
        CONFIG_MUX_DIFF_P1_N3 = 0x2000,
        CONFIG_MUX_DIFF_P2_N3 = 0x3000,
        CONFIG_RATE_128HZ = 0x0000,
        CONFIG_RATE_250HZ = 0x0020,
        CONFIG_RATE_490HZ = 0x0040,
        CONFIG_RATE_920HZ = 0x0060,
        CONFIG_RATE_1600HZ = 0x0080,
        CONFIG_RATE_2400HZ = 0x00A0,
        CONFIG_RATE_3300HZ = 0x00C0,
        CONFIG_PGA_MASK = 0X0E00,
        CONFIG_PGA_TWOTHIRDS = 0X0000  // +/- 6.144v
        ,
        CONFIG_PGA_1 = 0X0200  // +/- 4.096v
        ,
        CONFIG_PGA_2 = 0X0400  // +/- 2.048v (default)
        ,
        CONFIG_PGA_4 = 0X0600  // +/- 1.024v
        ,
        CONFIG_PGA_8 = 0X0800  // +/- 0.512v
        ,
        CONFIG_PGA_16 = 0X0A00  // +/- 0.256v
        ,
        CONFIG_CMODE_TRAD =
            0x0000  // Traditional comparator with hysteresis (default)
        ,
        CONFIG_CMODE_WINDOW = 0x0010  // Window comparator
        ,
        CONFIG_CPOL_ACTVLOW =
            0x0000  // ALERT/RDY pin is low when active (default)
        ,
        CONFIG_CPOL_ACTVHI = 0x0008  // ALERT/RDY pin is high when active
        ,
        CONFIG_CLAT_NONLAT = 0x0000  // Non-latching comparator (default)
        ,
        CONFIG_CLAT_LATCH = 0x0004  // Latching comparator
        ,
        CONFIG_CQUE_1CONV = 0x0000  // Assert ALERT/RDY after one conversions
        ,
        CONFIG_CQUE_2CONV = 0x0001  // Assert ALERT/RDY after two conversions
        ,
        CONFIG_CQUE_4CONV = 0x0002  // Assert ALERT/RDY after four conversions
        ,
        CONFIG_CQUE_NONE = 0x0003  // Disable the comparator and put ALERT/RDY
                                   // in high state (default)
    };

    // The ADS1015 can be configured for differential measurements with the
    // negative channel being either channel 1 or channel 3, however it is
    // recommended to only perform differential measurements between the
    // adjacent channels due to the internal capacitive network. This enum
    // defines the possible differential measurement configuration, but is not
    // known to the user which will call the more direct `readDifferentialP0N1`
    // and `readDifferentialP2N3` methods.
    enum class DifferentialConfig { P0_N1, P2_N3 };

    // map between programmable gain configuration and ADS1015 full scale range
    // in volts
    const std::map<Gain, FullScaleRange> gainToFSRMap{
        {Gain::xTWOTHIRDS, FullScaleRange::FSR_6_144},
        {Gain::xONE, FullScaleRange::FSR_4_096},
        {Gain::xTWO, FullScaleRange::FSR_2_048},  // default
        {Gain::xFOUR, FullScaleRange::FSR_1_024},
        {Gain::xEIGHT, FullScaleRange::FSR_0_512},
        {Gain::xSIXTEEN, FullScaleRange::FSR_0_256}};

    // map between programmable gain configuration and ADS1015 configuration
    // register values
    const std::map<Gain, Config> gainToConfigMap{
        {Gain::xTWOTHIRDS, Config::CONFIG_PGA_TWOTHIRDS},
        {Gain::xONE, Config::CONFIG_PGA_1},
        {Gain::xTWO, Config::CONFIG_PGA_2},  // default
        {Gain::xFOUR, Config::CONFIG_PGA_4},
        {Gain::xEIGHT, Config::CONFIG_PGA_8},
        {Gain::xSIXTEEN, Config::CONFIG_PGA_16}};

    const std::map<FullScaleRange, double> fsrToValMap{
        {FullScaleRange::FSR_6_144, 6.144}, {FullScaleRange::FSR_4_096, 4.096},
        {FullScaleRange::FSR_2_048, 2.048}, {FullScaleRange::FSR_1_024, 1.024},
        {FullScaleRange::FSR_0_512, 0.512}, {FullScaleRange::FSR_0_256, 0.256}};

    const std::map<FullScaleRange, Gain> fsrToGainMap{
        {FullScaleRange::FSR_6_144, Gain::xTWOTHIRDS},
        {FullScaleRange::FSR_4_096, Gain::xONE},
        {FullScaleRange::FSR_2_048, Gain::xTWO},
        {FullScaleRange::FSR_1_024, Gain::xFOUR},
        {FullScaleRange::FSR_0_512, Gain::xEIGHT},
        {FullScaleRange::FSR_0_256, Gain::xSIXTEEN}};

    std::shared_ptr<I2CCom> m_com;
    std::shared_ptr<LinearCalibration> m_calibration;

    // Note that for ADS1015, single-ended mode has 11-bit resolution (max val =
    // 0x7ff). Only when performing differential measurements do you get the
    // full 12-bit resolution.
    static const uint32_t m_maxValue = 0x7FF;
    static const uint32_t m_numChannels = 4;
    FullScaleRange m_fullscale_range;  // volts

    // some helper methods
    bool conversionComplete();
    Gain fsrToGain(FullScaleRange fsr);

    // methods for configuring the ADS1015
    void configSingleShot(uint16_t& config);
    void configPGA(uint16_t& config);
    void configSingleChannel(uint16_t& config, uint8_t channel);
    void configStartConversion(uint16_t& config);

    // methods for performing differential measurement
    int16_t readCountDifferential(DifferentialConfig config);
    double readDifferential(DifferentialConfig config);
};

#endif  // DEVCOM_ADS1015_H
