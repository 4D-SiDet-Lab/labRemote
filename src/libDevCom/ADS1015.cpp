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

ADS1015::ADS1015(double reference, std::shared_ptr<I2CCom> com)
    : ADCDevice(std::make_shared<LinearCalibration>(reference, m_maxValue)),
      m_calibration(std::make_shared<LinearCalibration>(reference, m_maxValue)),
      m_reference(reference),
      m_com(com) {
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

    // check that the provided reference is in the allowed set
    bool reference_allowed =
        vrefToGainMap.find(referenceToString()) != vrefToGainMap.end();
    if (!reference_allowed) {
        logger(logERROR)
            << __PRETTY_FUNCTION__
            << " Invalid voltage reference provided for ADS1015 device (="
            << reference << " Volts)";
        logger(logERROR) << __PRETTY_FUNCTION__
                         << " Allowed voltage references for ADS1015 devices:";
        for (const auto ref : vrefToGainMap) {
            logger(logERROR) << "    " << ref.first << " Volts";
        }
        throw std::runtime_error("Invalid ADS1015 voltage reference");
    }
}

int32_t ADS1015::readCount() {
    // set channel to default channel (channel 3 for testing purposes now)
    return readCount(3);
}

int32_t ADS1015::readCount(uint8_t channel) {
    uint16_t config = 0;
    setSingleShot(config);

    // set the gain associated with the specified reference
    setPGA(config);

    // set the channel to sample from
    setSingleChannel(config, channel);

    // set 'start single-conversion' bit
    setStartConversion(config);

    // configure the ADC for single shot conversion on the specified channel
    m_com->write_reg16(static_cast<uint16_t>(Address::POINTER_CONFIG), config);
    std::this_thread::sleep_for(std::chrono::microseconds(1000));

    uint16_t result =
        m_com->read_reg16(static_cast<uint16_t>(Address::POINTER_CONVERT));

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

std::string ADS1015::referenceToString() {
    static std::map<double, std::string> ref_cache;
    std::string vref_str;
    if (ref_cache.find(m_reference) != ref_cache.end()) {
        vref_str = ref_cache.at(m_reference);
    } else {
        std::stringstream sx;
        sx << std::fixed << std::setprecision(3) << m_reference;
        vref_str = sx.str();
        ref_cache[m_reference] = vref_str;
    }
    return vref_str;
}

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
    config |= static_cast<uint16_t>(vrefToGainMap.at(referenceToString()));
}

void ADS1015::setStartConversion(uint16_t& config) {
    // set 'start single-conversion' bit
    config |= static_cast<uint16_t>(Config::CONFIG_OS_SINGLE);
}

void ADS1015::setVoltageReference(double val) {
    std::stringstream ref_str;
    ref_str << std::fixed << std::setprecision(3) << val;
    bool is_valid_reference =
        vrefToGainMap.find(ref_str.str()) != vrefToGainMap.end();
    if (!is_valid_reference) {
        logger(logERROR) << __PRETTY_FUNCTION__
                         << " Invalid voltage reference value provided (="
                         << val << ")";
        logger(logERROR)
            << __PRETTY_FUNCTION__
            << " Valid voltage reference settings for ADS1015 are:";
        for (const auto vref : vrefToGainMap) {
            logger(logERROR) << __PRETTY_FUNCTION__ << "   " << vref.first;
        }
        throw std::runtime_error("Invalid voltage reference value provided");
    }

    m_reference = val;
    m_calibration = std::make_shared<LinearCalibration>(val, m_maxValue);
    this->setCalibration(m_calibration);
}
