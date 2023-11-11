#include "SCPIPs.h"

#include <algorithm>
#include <thread>

#include "Logger.h"
#include "ScopeLock.h"
#include "StringUtils.h"

// Register power supply
#include "PowerSupplyRegistry.h"
REGISTER_POWERSUPPLY(SCPIPs)

SCPIPs::SCPIPs(const std::string& name, std::vector<std::string> models,
               unsigned maxChannels)
    : IPowerSupply(name, models), m_maxChannels(maxChannels) {}

bool SCPIPs::ping() {
    std::string result = m_com->sendreceive("*IDN?");
    return !result.empty();
}

void SCPIPs::reset() {
    send("*RST");

    if (!ping()) throw std::runtime_error("No communication after reset.");
}

std::string SCPIPs::identify() {
    std::string idn = m_com->sendreceive("*IDN?");
    return idn;
}

void SCPIPs::turnOn(unsigned channel, bool critical) {
    send("OUTPUT ON", channel, critical);
}

void SCPIPs::turnOff(unsigned channel) { send("OUTPUT OFF", channel); }

bool SCPIPs::isOn(unsigned channel) {
    std::string response = SCPIPs::sendreceive(":OUTPUT?", channel);
    utils::rtrim(response);

    return response == "1";
}

void SCPIPs::setChannel(unsigned channel) {
    if (m_maxChannels > 0) {  // In-range channel check
        if (channel > m_maxChannels)
            throw std::runtime_error("Invalid channel: " +
                                     std::to_string(channel));
    }

    if (m_maxChannels == 1) return;  // No need to change channel

    send("INST:NSEL " + std::to_string(channel));
}

void SCPIPs::setCurrentLevel(double cur, unsigned channel, bool critical) {
    send("CURRENT " + std::to_string(cur), channel, critical);
}

double SCPIPs::getCurrentLevel(unsigned channel) {
    return std::stod(sendreceive("CURRENT?", channel));
}

void SCPIPs::setCurrentProtect(double maxcur, unsigned channel, bool critical) {
    send("CURRENT " + std::to_string(maxcur), channel, critical);
}

double SCPIPs::getCurrentProtect(unsigned channel) { return getCurrentLevel(); }

double SCPIPs::measureCurrent(unsigned channel) {
    return std::stod(sendreceive("MEAS:CURR?", channel));
}

void SCPIPs::setVoltageLevel(double volt, unsigned channel, bool critical) {
    send("VOLTAGE " + std::to_string(volt), channel, critical);
}

double SCPIPs::getVoltageLevel(unsigned channel) {
    return std::stod(sendreceive("VOLTAGE?", channel));
}

void SCPIPs::setVoltageProtect(double maxvolt, unsigned channel,
                               bool critical) {
    send("VOLTAGE " + std::to_string(maxvolt), channel, critical);
}

double SCPIPs::getVoltageProtect(unsigned channel) { return getVoltageLevel(); }

double SCPIPs::measureVoltage(unsigned channel) {
    return std::stod(sendreceive("MEAS:VOLT?", channel));
}

void SCPIPs::send(const std::string& cmd, bool critical) {
    ScopeLock lock(m_com);

    m_com->send(cmd, critical);
    std::string opcreply = m_com->sendreceive("*OPC?");
    utils::rtrim(opcreply);
    if (opcreply != "1") throw std::runtime_error("SCPI command not completed");
}

void SCPIPs::send(const std::string& cmd, unsigned channel, bool critical) {
    if (m_maxChannels > 0) {  // In-range channel check
        if (channel > m_maxChannels)
            throw std::runtime_error("Invalid channel: " +
                                     std::to_string(channel));
    }
    ScopeLock lock(m_com);
    if (m_maxChannels != 1) m_com->send("INST:NSEL " + std::to_string(channel));

    send(cmd, critical);
}

std::string SCPIPs::sendreceive(const std::string& cmd, bool critical) {
    return m_com->sendreceive(cmd, critical);
}

std::string SCPIPs::sendreceive(const std::string& cmd, unsigned channel,
                                bool critical) {
    if (m_maxChannels > 0) {  // In-range channel check
        if (channel > m_maxChannels)
            throw std::runtime_error("Invalid channel: " +
                                     std::to_string(channel));
    }

    ScopeLock lock(m_com);
    if (m_maxChannels != 1) m_com->send("INST:NSEL " + std::to_string(channel));

    std::string ret = sendreceive(cmd, critical);
    return ret;
}
