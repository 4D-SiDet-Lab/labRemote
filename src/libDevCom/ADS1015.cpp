#include "ADS1015.h"

// std/stl
#include <algorithm>  // std::find
#include <chrono>
#include <iomanip>
#include <sstream>
#include <string>
#include <thread>  // std::this_thread

// labRemote
#include "DeviceComRegistry.h"
#include "I2CCom.h"
#include "LinearCalibration.h"
#include "Logger.h"
REGISTER_DEVCOM(ADS1015, ADCDevice)

ADS1015::ADS1015(Gain gain, std::shared_ptr<I2CCom> com)
    : ADCDevice(std::make_shared<LinearCalibration>(
          std::stof(gainToFSRMap.at(gain)), m_maxValue)) {
    double full_scale_range = std::stof(gainToFSRMap.at(gain));
    init(full_scale_range, com);
}

ADS1015::ADS1015(double full_scale_range, std::shared_ptr<I2CCom> com)
    : ADCDevice(
          std::make_shared<LinearCalibration>(full_scale_range, m_maxValue)) {
    init(full_scale_range, com);
}

void ADS1015::init(double full_scale_range, std::shared_ptr<I2CCom> com) {
    m_calibration =
        std::make_shared<LinearCalibration>(full_scale_range, m_maxValue);
    m_fullscale_range = full_scale_range;
    m_com = com;

    // check that the I2C bus address is in the allowed set
    bool address_allowed =
        std::find(allowedAddresses.begin(), allowedAddresses.end(),
                  static_cast<uint8_t>(com->deviceAddr())) !=
        allowedAddresses.end();
    if (!address_allowed) {
        logger(logERROR) << __PRETTY_FUNCTION__
                         << " Invalid I2C device address for ADS1015 given (="
                         << com->deviceAddr() << ")";
        logger(logERROR) << __PRETTY_FUNCTION__
                         << " Allowed addresses for ADS1015 device:";
        for (const auto addr : allowedAddresses) {
            logger(logERROR) << "    0x" << std::hex << addr << "\n";
        }
        throw std::runtime_error("Invalid device address");
    }
    logger(logDEBUG) << __PRETTY_FUNCTION__ << " ADS1015 at address 0x"
                     << std::hex << com->deviceAddr();

    // check that the provided FSR is in the allowed set
    bool fsr_is_allowed = fsrIsValid(full_scale_range);
    if (!fsr_is_allowed) {
        logger(logERROR) << __PRETTY_FUNCTION__
                         << " Invalid fullscale range associated with selected "
                            "gain provided for ADS1015 device (="
                         << full_scale_range << " Volts)";
        logger(logERROR) << __PRETTY_FUNCTION__
                         << " Allowed fullscale ranges for ADS1015 devices:";
        for (const auto g : gainToFSRMap) {
            logger(logERROR) << "    " << g.second << " Volts";
        }
        throw std::runtime_error("Invalid ADS1015 fullscale range");
    }
}

int32_t ADS1015::readCount() {
    // set channel to default channel (channel 3 for testing purposes now)
    return readCount(3);
}

int32_t ADS1015::readCount(uint8_t channel) {
    uint16_t config = 0;
    setSingleShot(config);

    // set the programmable gain amplifier configuration
    setPGA(config);

    // set the channel to sample from
    setSingleChannel(config, channel);

    // set 'start single-conversion' bit
    setStartConversion(config);

    // write the configuration
    m_com->write_reg16(static_cast<uint16_t>(Address::POINTER_CONFIG), config);
    while (!conversionComplete()) {
    }

    uint16_t result =
        m_com->read_reg16(static_cast<uint16_t>(Address::POINTER_CONVERT));

    // ADS1015 writes 12-bit results shifted by four, so remove the shift
    result = result >> 4;
    return static_cast<int32_t>(result);
}

void ADS1015::readCount(const std::vector<uint8_t>& channels,
                        std::vector<int32_t>& counts) {
    counts.clear();
    for (const auto channel : channels) {
        counts.push_back(readCount(channel));
    }
}

std::string ADS1015::fsrToString() { return fsrValToString(m_fullscale_range); }

void ADS1015::setSingleChannel(uint16_t& config, uint8_t channel) {
    switch (channel) {
        case 0:
            config |= static_cast<uint16_t>(Config::CONFIG_MUX_SINGLE_0);
            break;
        case 1:
            config |= static_cast<uint16_t>(Config::CONFIG_MUX_SINGLE_1);
            break;
        case 2:
            config |= static_cast<uint16_t>(Config::CONFIG_MUX_SINGLE_2);
            break;
        case 3:
            config |= static_cast<uint16_t>(Config::CONFIG_MUX_SINGLE_3);
            break;
        default:
            std::stringstream e;
            e << "Invalid channel provided for ADS1015 device (channel given = "
              << channel << ")";
            throw std::runtime_error(e.str());
            break;
    }
}

void ADS1015::setSingleShot(uint16_t& config) {
    config |=
        static_cast<uint16_t>(
            Config::CONFIG_CQUE_NONE) |  // Disable the comparator (default val)
        static_cast<uint16_t>(
            Config::CONFIG_CLAT_NONLAT) |  // Non-latching (default val)
        static_cast<uint16_t>(
            Config::CONFIG_CPOL_ACTVLOW) |  // Alert/Rdy active low   (default
                                            // val)
        static_cast<uint16_t>(
            Config::CONFIG_CMODE_TRAD) |  // Traditional comparator (default
                                          // val)
        static_cast<uint16_t>(
            Config::CONFIG_RATE_1600HZ) |  // 1600 samples per second (default)
        static_cast<uint16_t>(
            Config::CONFIG_MODE_SINGLE);  // Single-shot mode (default)
}

void ADS1015::setPGA(uint16_t& config) {
    // configure programmable gain amplifier based on the configured voltage
    // reference
    auto gain = fsrToGain(m_fullscale_range);
    config |= static_cast<uint16_t>(gainToConfigMap.at(gain));
}

void ADS1015::setStartConversion(uint16_t& config) {
    // set 'start single-conversion' bit
    config |= static_cast<uint16_t>(Config::CONFIG_OS_SINGLE);
}

ADS1015::Gain ADS1015::fsrToGain(double fullscale_range) {
    std::string fsr_str = fsrValToString(fullscale_range);
    for (const auto g : gainToFSRMap) {
        if (g.second == fsr_str) {
            return g.first;
        }
    }
    logger(logERROR) << __PRETTY_FUNCTION__
                     << " No gain associated with fullscale range "
                     << fullscale_range << " Volts";
    throw std::runtime_error("Invalid fullscale range value");
}

std::string ADS1015::fsrValToString(double val) {
    std::stringstream sx;
    sx << std::fixed << std::setprecision(3) << val;
    return sx.str();
}

bool ADS1015::fsrIsValid(double val) {
    bool is_valid = false;
    std::string fsr_str = fsrValToString(val);
    for (const auto g : gainToFSRMap) {
        if (g.second == fsr_str) {
            is_valid = true;
            break;
        }
    }
    return is_valid;
}

void ADS1015::setGain(Gain gain) {
    double fsr = std::stof(gainToFSRMap.at(gain));
    setFullScaleRange(fsr);
}

void ADS1015::setFullScaleRange(double val) {
    std::string ref_str = fsrValToString(val);
    bool is_valid_fsr = false;
    for (const auto g : gainToFSRMap) {
        if (g.second == ref_str) {
            is_valid_fsr = true;
            break;
        }
    }
    if (!is_valid_fsr) {
        logger(logERROR) << __PRETTY_FUNCTION__
                         << " Invalid full scale range provided (=" << val
                         << ")";
        logger(logERROR) << __PRETTY_FUNCTION__
                         << " Valid full scale range settings for ADS1015 are:";
        for (const auto g : gainToFSRMap) {
            logger(logERROR) << __PRETTY_FUNCTION__ << "    " << g.second;
        }
        throw std::runtime_error("Invalid full scale range value provided");
    }

    m_fullscale_range = val;
    m_calibration = std::make_shared<LinearCalibration>(val, m_maxValue);
    this->setCalibration(m_calibration);
}

double ADS1015::readDifferentialP0N1() {
    return readDifferential(DifferentialConfig::P0_N1);
}

double ADS1015::readDifferentialP2N3() {
    return readDifferential(DifferentialConfig::P2_N3);
}

double ADS1015::readDifferential(DifferentialConfig diff_config) {
    int16_t counts = readCountDifferential(diff_config);
    double multiplier = m_fullscale_range / m_maxValue;
    logger(logINFO) << __PRETTY_FUNCTION__ << " counts = " << counts
                    << ", multiplier = " << multiplier;
    return counts * multiplier;
}

int16_t ADS1015::readCountDifferentialP0N1() {
    return readCountDifferential(DifferentialConfig::P0_N1);
}

int16_t ADS1015::readCountDifferentialP2N3() {
    return readCountDifferential(DifferentialConfig::P2_N3);
}

int16_t ADS1015::readCountDifferential(DifferentialConfig diff_config) {
    uint16_t config = 0;

    // set single shot conifguration
    setSingleShot(config);

    // set the programmable gain amplifier configuration
    setPGA(config);

    // set the differential channel mux
    switch (diff_config) {
        case DifferentialConfig::P0_N1:
            config |= static_cast<uint16_t>(Config::CONFIG_MUX_DIFF_P0_N1);
            break;
        case DifferentialConfig::P2_N3:
            config |= static_cast<uint16_t>(Config::CONFIG_MUX_DIFF_P2_N3);
            break;
        default:
            throw std::runtime_error(
                "Invalid differential channel config provided for ADS1015 "
                "device");
            break;
    }

    // set the 'start signle-conversion' bit
    setStartConversion(config);

    // write the configuration
    m_com->write_reg16(static_cast<uint16_t>(Address::POINTER_CONFIG), config);
    while (!conversionComplete()) {
    }

    uint16_t raw_result =
        m_com->read_reg16(static_cast<uint16_t>(Address::POINTER_CONVERT));

    logger(logINFO) << __PRETTY_FUNCTION__ << " raw_result = " << raw_result;
    // ADS1015 writes 12-bit results shifted by four, so remove the shift
    raw_result = raw_result >> 4;
    logger(logINFO) << __PRETTY_FUNCTION__
                    << " shifted raw_result = " << raw_result;

    // differential measurements are signed, so check the sign bit
    if (raw_result > 0x07FF) {
        // negative number: set the sign bit
        raw_result |= 0xF000;
    }

    // return the signed interpretation
    return static_cast<int16_t>(raw_result);
}

bool ADS1015::conversionComplete() {
    uint16_t reg =
        m_com->read_reg16(static_cast<uint16_t>(Address::POINTER_CONFIG));
    return (reg & 0x8000) != 0;
}
