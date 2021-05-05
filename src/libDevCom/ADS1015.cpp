#include "ADS1015.h"

// std/stl
#include <algorithm>  // std::find, std::find_if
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

          fsrToValMap.at(gainToFSRMap.at(gain)), m_maxValue)) {
    double full_scale_range = fsrToValMap.at(gainToFSRMap.at(gain));
    init(gainToFSRMap.at(gain), com);
}

ADS1015::ADS1015(FullScaleRange full_scale_range, std::shared_ptr<I2CCom> com)
    : ADCDevice(std::make_shared<LinearCalibration>(
          fsrToValMap.at(full_scale_range), m_maxValue)) {
    init(full_scale_range, com);
}

// void ADS1015::init(double full_scale_range, std::shared_ptr<I2CCom> com) {
void ADS1015::init(FullScaleRange range, std::shared_ptr<I2CCom> com) {
    double full_scale_range = fsrToValMap.at(range);
    m_calibration =
        std::make_shared<LinearCalibration>(full_scale_range, m_maxValue);
    m_fullscale_range = range;
    m_com = com;
}

int32_t ADS1015::readCount() {
    // set channel to default channel (channel 3 for testing purposes now)
    return readCount(3);
}

int32_t ADS1015::readCount(uint8_t channel) {
    uint16_t config = 0;
    configSingleShot(config);

    // set the programmable gain amplifier configuration
    configPGA(config);

    // set the channel to sample from
    configSingleChannel(config, channel);

    // set 'start single-conversion' bit
    configStartConversion(config);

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
    for (const uint8_t channel : channels) {
        counts.push_back(readCount(channel));
    }
}

void ADS1015::configSingleChannel(uint16_t& config, uint8_t channel) {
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

void ADS1015::configSingleShot(uint16_t& config) {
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

void ADS1015::configPGA(uint16_t& config) {
    // configure programmable gain amplifier based on the configured voltage
    // reference
    Gain gain = gainFromFSR(m_fullscale_range);
    config |= static_cast<uint16_t>(gainToConfigMap.at(gain));
}

void ADS1015::configStartConversion(uint16_t& config) {
    // set 'start single-conversion' bit
    config |= static_cast<uint16_t>(Config::CONFIG_OS_SINGLE);
}

void ADS1015::setGain(Gain gain) { setFullScaleRange(gainToFSRMap.at(gain)); }

void ADS1015::setFullScaleRange(FullScaleRange range) {
    double full_scale_range = fsrToValMap.at(range);
    m_fullscale_range = range;
    m_calibration =
        std::make_shared<LinearCalibration>(full_scale_range, m_maxValue);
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
    double multiplier = fsrToValMap.at(m_fullscale_range) / m_maxValue;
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
    configSingleShot(config);

    // set the programmable gain amplifier configuration
    configPGA(config);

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
    configStartConversion(config);

    // write the configuration
    m_com->write_reg16(static_cast<uint16_t>(Address::POINTER_CONFIG), config);
    while (!conversionComplete()) {
    }

    uint16_t raw_result =
        m_com->read_reg16(static_cast<uint16_t>(Address::POINTER_CONVERT));

    // ADS1015 writes 12-bit results shifted by four, so remove the shift
    raw_result = raw_result >> 4;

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

ADS1015::Gain ADS1015::gainFromFSR(FullScaleRange range) {

    auto it = std::find_if(gainToFSRMap.begin(), gainToFSRMap.end(),
            [&range](const std::pair<Gain, FullScaleRange>& item) {
                            return item.second == range;
                    });

    // shouldn't happen
    if(it == gainToFSRMap.end()) {
        throw std::runtime_error("Invalid FullScaleRange value");
    }
    return it->first;
}
