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
 * [Datasheet](https://cdn.sparkfun.com/assets/a/c/4/9/b/ads1015.pdf)
 */
class ADS1015 : public ADCDevice {
 public:

    enum class Gain {
        xTWOTHIRDS,
        xONE,
        xTWO,
        xFOUR,
        xEIGHT,
        xSIXTEEN
    };

    ADS1015(double fullscale_range, std::shared_ptr<I2CCom> com);
    ADS1015(Gain gain, std::shared_ptr<I2CCom> com);
    virtual ~ADS1015() {}

    virtual int32_t readCount();
    virtual int32_t readCount(uint8_t channel);
    virtual void readCount(const std::vector<uint8_t>& channels,
                           std::vector<int32_t>& data);

    // The ADS1015 has an internal programmable gain amplifier at the
    // input stage (applied to the analog signals prior to digitization).
    // Depending on the gain setting, the full scale range of the ADC (the maximum
    // analog value that saturates the digital output) changes.
    void setGain(Gain gain);
    void setFullScaleRange(double val);

 private:
    void init(double full_scale_range, std::shared_ptr<I2CCom> com);

    const std::vector<uint8_t> allowedAddresses{0x48, 0x49, 0x4A, 0x4B};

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

    // map between programmable gain configuration and ADS1015 full scale range in volts
    const std::map<Gain, std::string> gainToFSRMap{
        {Gain::xTWOTHIRDS, "6.144"},
        {Gain::xONE, "4.096"},
        {Gain::xTWO, "2.048"}, // default
        {Gain::xFOUR, "1.024"},
        {Gain::xEIGHT, "0.512"},
        {Gain::xSIXTEEN, "0.256"}
    };

    // map between programmable gain configuration and ADS1015 configuration register values
    const std::map<Gain, Config> gainToConfigMap{
        {Gain::xTWOTHIRDS, Config::CONFIG_PGA_TWOTHIRDS},
        {Gain::xONE, Config::CONFIG_PGA_1},
        {Gain::xTWO, Config::CONFIG_PGA_2}, // default
        {Gain::xFOUR, Config::CONFIG_PGA_4},
        {Gain::xEIGHT, Config::CONFIG_PGA_8},
        {Gain::xSIXTEEN, Config::CONFIG_PGA_16}
    };

    std::shared_ptr<I2CCom> m_com;
    std::shared_ptr<LinearCalibration> m_calibration;

    // Note that for ADS1015, single-ended mode has 11-bit resolution (max val =
    // 0x7ff). Only when performing differential measurements do you get the
    // full 12-bit resolution.
    static const uint32_t m_maxValue = 0x7FF;
    static const uint32_t m_numChannels = 4;
    double m_fullscale_range; // volts

    // some helper methods
    Gain fsrToGain(double fsr);
    std::string fsrToString();
    std::string fsrValToString(double val);
    bool fsrIsValid(double val);

    // methods for configuring the ADS1015
    void setSingleShot(uint16_t& config);
    void setPGA(uint16_t& config);
    void setSingleChannel(uint16_t& config, uint8_t channel);
    void setStartConversion(uint16_t& config);
};

#endif  // DEVCOM_ADS1015_H
