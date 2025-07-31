#include "DT803xPs.h"

#include <algorithm>
#include <thread>

#include "Logger.h"
#include "ScopeLock.h"
#include "TextSerialCom.h"

// Register power supply
#include "PowerSupplyRegistry.h"
REGISTER_POWERSUPPLY(DT803xPs)

#include <chrono>
#include <thread>

DT803xPs::DT803xPs(const std::string& name,
                   const std::vector<std::string>& models, Polarity output,
                   bool configurablePolarity, double imaxl,
                   unsigned maxChannels)
    : IPowerSupply(name, models),
      m_output(output),
      m_configPolarity(configurablePolarity),
      m_imaxl(imaxl),
      m_maxChannels(maxChannels) {
    m_status.clear();
}

void DT803xPs::reset() {
    if (m_maxChannels > 1) {
        command(m_maxChannels, "SET", "OFF");
    } else {
        command("SET", "OFF");
    }
    command("SET", "BDCLR");

    std::string result = identify();
    if (result.empty())
        throw std::runtime_error("No communication after reset.");
}

std::string DT803xPs::identify() {
    std::string idn = command("MON", "BDNAME");
    return idn;
}

bool DT803xPs::ping() {
    std::string result = command("MON", "BDNAME");
    return !result.empty();
}

void DT803xPs::checkCompatibilityList() {
    IPowerSupply::checkCompatibilityList();
    if (m_configPolarity) {
        Polarity pol = polarity();
        if (pol != m_output)
            throw std::runtime_error("Wrong polarity detected");
    }
}

void DT803xPs::turnOn(unsigned channel, bool critical) {
    if (m_maxChannels == 1 && channel != 1)
        throw std::runtime_error(
            "Set the channel to 1 for single channel power-supply");
    command("SET", "BDCLR");  // try to clear the interlock
    command(channel, "SET", "PW", "ON", critical);
    waitRamp(channel);
    if ((status(channel) & (Status::Interlock)) != 0)
        throw std::runtime_error(
            "PS is interlocked and cannot be reset by software, cannot turn "
            "on");
}

void DT803xPs::turnOff(unsigned channel) {
    if (m_maxChannels == 1 && channel != 1)
        throw std::runtime_error(
            "Set the channel to 1 for single channel power-supply");

    command(channel, "SET", "PW", "OFF");
    waitRamp(channel);
}

bool DT803xPs::isOn(unsigned channel) {
    if ((status(channel) & (Status::On)) != 0) return true;
    return false;
}

bool DT803xPs::isKilled(unsigned channel) {
    uint16_t statusValue = status(channel);
    if (((statusValue & Status::Interlock) != 0) ||
        ((statusValue & Status::Kill) != 0))
        return true;
    return false;
}

bool DT803xPs::isRamping(unsigned channel) {
    uint16_t statusValue = status(channel);
    if (((statusValue & Status::RampingUp) != 0) ||
        ((statusValue & Status::RampingDown) != 0))
        return true;
    return false;
}

bool DT803xPs::isOVC(unsigned channel) {
    if ((status(channel) & (Status::OVC)) != 0) return true;
    return false;
}

//---------rely on m_status to be up-to-date---------//
std::vector<bool> DT803xPs::getAllChannelsOVCStatus() {
    if (m_maxChannels == 1)
        throw std::runtime_error(
            "Cannot read multiple channels for single channel power-supply");

    std::vector<bool> ovcStatus;
    for (auto& element : m_status) {
        ovcStatus.push_back(((element & Status::OVC) != 0));
    }
    return ovcStatus;
}

std::vector<bool> DT803xPs::getAllChannelsKillStatus() {
    if (m_maxChannels == 1)
        throw std::runtime_error(
            "Cannot read multiple channels for single channel power-supply");

    std::vector<bool> killStatus;
    for (auto& element : m_status) {
        killStatus.push_back(((element & Status::Interlock) != 0) ||
                             ((element & Status::Kill) != 0));
    }
    return killStatus;
}

std::vector<bool> DT803xPs::getAllChannelsRampStatus() {
    if (m_maxChannels == 1)
        throw std::runtime_error(
            "Cannot read multiple channels for single channel power-supply");

    std::vector<bool> rampStatus;
    for (auto& element : m_status) {
        rampStatus.push_back(((element & Status::RampingUp) != 0) ||
                             ((element & Status::RampingDown) != 0));
    }
    return rampStatus;
}
//---------rely on m_status to be up-to-date-END------//

double DT803xPs::readRUP(unsigned channel) {
    if (m_maxChannels == 1 && channel != 1)
        throw std::runtime_error(
            "Set the channel to 1 for single channel power-supply");

    return std::stod(command(channel, "MON", "RUP"));
}

void DT803xPs::setRUP(double value, unsigned channel) {
    if (m_maxChannels == 1 && channel != 1)
        throw std::runtime_error(
            "Set the channel to 1 for single channel power-supply");

    command(channel, "SET", "RUP", std::to_string(value));
}

double DT803xPs::readRDWN(unsigned channel) {
    if (m_maxChannels == 1 && channel != 1)
        throw std::runtime_error(
            "Set the channel to 1 for single channel power-supply");

    return std::stod(command(channel, "MON", "RDWN"));
}

void DT803xPs::setRDWN(double value, unsigned channel) {
    if (m_maxChannels == 1 && channel != 1)
        throw std::runtime_error(
            "Set the channel to 1 for single channel power-supply");

    command(channel, "SET", "RDWN", std::to_string(value));
}

void DT803xPs::rampVoltageLevel(double volt, double rate, unsigned channel) {
    if (m_maxChannels == 1 && channel != 1)
        throw std::runtime_error(
            "Set the channel to 1 for single channel power-supply");

    if (rate < 0)
        throw std::runtime_error(
            "rampVoltageLevel: ramp rate must be positive");

    // Set ramping up and down rate
    setRUP(rate, channel);
    setRDWN(rate, channel);

    command(channel, "SET", "VSET", std::to_string(checkPolarity(volt)));
    waitRamp(channel);
}

void DT803xPs::setCurrentLevel(double cur, unsigned channel, bool critical) {
    if (m_maxChannels == 1 && channel != 1)
        throw std::runtime_error(
            "Set the channel to 1 for single channel power-supply");

    cur = checkPolarity(cur);

    // Set the optimal range for the requested maximum current
    if (cur < m_imaxl) {  // set low range for small currents
        setIMonRange(IMonRange::Low, channel, critical);
    } else {  // use high range for large currents
        setIMonRange(IMonRange::High, channel, critical);
    }
    // Set the maximum current
    command(channel, "SET", "ISET", std::to_string(cur * 1e6), critical);
}

double DT803xPs::getCurrentLevel(unsigned channel) {
    if (m_maxChannels == 1 && channel != 1)
        throw std::runtime_error(
            "Set the channel to 1 for single channel power-supply");

    return convertPolarity(std::stod(command(channel, "MON", "ISET")) / 1e6);
}

std::vector<double> DT803xPs::getCurrentLevelAll() {
    if (m_maxChannels == 1)
        throw std::runtime_error(
            "Cannot read multiple channels for single channel power-supply");

    std::string list = command(m_maxChannels, "MON", "ISET");

    // Parse the list
    std::string tmp;
    std::stringstream ss(list);
    std::vector<double> output;

    while (getline(ss, tmp, ';')) {
        output.push_back(convertPolarity(std::stod(tmp) / 1e6));
    }

    return output;
}

void DT803xPs::setCurrentProtect(double maxcur, unsigned channel,
                                 bool critical) {
    if (m_maxChannels == 1 && channel != 1)
        throw std::runtime_error(
            "Set the channel to 1 for single channel power-supply");

    setCurrentLevel(convertPolarity(maxcur), channel, critical);
}

double DT803xPs::getCurrentProtect(unsigned channel) {
    if (m_maxChannels == 1 && channel != 1)
        throw std::runtime_error(
            "Set the channel to 1 for single channel power-supply");

    return std::fabs(getCurrentLevel(channel));
}

double DT803xPs::measureCurrent(unsigned channel) {
    if (m_maxChannels == 1 && channel != 1)
        throw std::runtime_error(
            "Set the channel to 1 for single channel power-supply");

    return convertPolarity(std::stod(command(channel, "MON", "IMON")) / 1e6);
}

std::vector<double> DT803xPs::measureCurrentAll() {
    if (m_maxChannels == 1)
        throw std::runtime_error(
            "Cannot read multiple channels for single channel power-supply");

    std::string list = command(m_maxChannels, "MON", "IMON");

    // Parse the list
    std::string tmp;
    std::stringstream ss(list);
    std::vector<double> output;

    while (getline(ss, tmp, ';')) {
        output.push_back(convertPolarity(std::stod(tmp) / 1e6));
    }

    return output;
}

void DT803xPs::setVoltageLevel(double volt, unsigned channel, bool critical) {
    if (m_maxChannels == 1 && channel != 1)
        throw std::runtime_error(
            "Set the channel to 1 for single channel power-supply");

    command(channel, "SET", "VSET", std::to_string(checkPolarity(volt)),
            critical);
    waitRamp(channel);
}

double DT803xPs::getVoltageLevel(unsigned channel) {
    if (m_maxChannels == 1 && channel != 1)
        throw std::runtime_error(
            "Set the channel to 1 for single channel power-supply");

    return convertPolarity(std::stod(command(channel, "MON", "VSET")));
}

std::vector<double> DT803xPs::getVoltageLevelAll() {
    if (m_maxChannels == 1)
        throw std::runtime_error(
            "Cannot read multiple channels for single channel power-supply");

    std::string list = command(m_maxChannels, "MON", "VSET");

    // Parse the list
    std::string tmp;
    std::stringstream ss(list);
    std::vector<double> output;

    while (getline(ss, tmp, ';')) {
        output.push_back(convertPolarity(std::stod(tmp)));
    }

    return output;
}

void DT803xPs::setVoltageProtect(double maxvolt, unsigned channel,
                                 bool critical) {
    if (m_maxChannels == 1 && channel != 1)
        throw std::runtime_error(
            "Set the channel to 1 for single channel power-supply");

    setVoltageLevel(convertPolarity(maxvolt), channel, critical);
}

double DT803xPs::getVoltageProtect(unsigned channel) {
    if (m_maxChannels == 1 && channel != 1)
        throw std::runtime_error(
            "Set the channel to 1 for single channel power-supply");

    return std::fabs(getVoltageLevel(channel));
}

double DT803xPs::measureVoltage(unsigned channel) {
    if (m_maxChannels == 1 && channel != 1)
        throw std::runtime_error(
            "Set the channel to 1 for single channel power-supply");

    return convertPolarity(std::stod(command(channel, "MON", "VMON")));
}

std::vector<double> DT803xPs::measureVoltageAll() {
    if (m_maxChannels == 1)
        throw std::runtime_error(
            "Cannot read multiple channels for single channel power-supply");

    std::string list = command(m_maxChannels, "MON", "VMON");

    // Parse the list
    std::string tmp;
    std::stringstream ss(list);
    std::vector<double> output;

    while (getline(ss, tmp, ';')) {
        output.push_back(convertPolarity(std::stod(tmp)));
    }

    return output;
}

uint16_t DT803xPs::status(unsigned channel) {
    if (m_maxChannels == 1 && channel != 1)
        throw std::runtime_error(
            "Set the channel to 1 for single channel power-supply");

    return std::stoi(command(channel, "MON", "STATUS")) & 0xFFFF;
}

void DT803xPs::fill_status() {
    if (m_maxChannels == 1)
        throw std::runtime_error(
            "Cannot read multiple channels for single channel power-supply");

    m_status.clear();

    std::string status_str = command(m_maxChannels, "MON", "STATUS");
    std::istringstream ss(status_str);
    std::string token;
    while (std::getline(ss, token, ';')) {
        m_status.push_back(std::stoi(token));
    }
}

DT803xPs::Polarity DT803xPs::polarity(unsigned channel) {
    if (m_maxChannels == 1 && channel != 1)
        throw std::runtime_error(
            "Set the channel to 1 for single channel power-supply");

    std::string polstr = command(channel, "MON", "POLARITY");
    if (polstr == "-")
        return Polarity::Negative;
    else
        return Polarity::Positive;
}

void DT803xPs::setIMonRange(IMonRange range, unsigned channel, bool critical) {
    if (m_maxChannels == 1 && channel != 1)
        throw std::runtime_error(
            "Set the channel to 1 for single channel power-supply");

    command(channel, "SET", "IMRANGE",
            (range == IMonRange::Low) ? "LOW" : "HIGH", critical);
}

DT803xPs::IMonRange DT803xPs::getIMonRange(unsigned channel) {
    if (m_maxChannels == 1 && channel != 1)
        throw std::runtime_error(
            "Set the channel to 1 for single channel power-supply");

    return (command(channel, "MON", "IMRANGE") == "LOW") ? IMonRange::Low
                                                         : IMonRange::High;
}

void DT803xPs::waitRamp(unsigned channel) {
    if (m_maxChannels == 1 && channel != 1)
        throw std::runtime_error(
            "Set the channel to 1 for single channel power-supply");

    do {
        std::this_thread::sleep_for(std::chrono::seconds(1));
        logger(logDEBUG) << __PRETTY_FUNCTION__
                         << " -> ramping: " << measureVoltage(channel) << "V";
    } while ((status(channel) & (Status::RampingUp | Status::RampingDown)) !=
             0);
}

std::string DT803xPs::command(const std::string& cmd, const std::string& par,
                              const std::string& value, bool critical) {
    return command(999, cmd, par, value, critical);
}

std::string DT803xPs::command(unsigned channel, const std::string& cmd,
                              const std::string& par, const std::string& value,
                              bool critical) {
    // Build command
    std::string tosend = "$CMD:" + cmd;  //+ ",PAR:" + par;
    if ((m_maxChannels > 1) && (channel != 999) && (channel <= m_maxChannels)) {
        tosend += ",CH:";
        tosend += std::to_string(channel);
    } else if (channel > m_maxChannels && channel != 999) {
        throw std::runtime_error("Invalid channel: " + std::to_string(channel));
    }
    tosend += ",PAR:" + par;
    if (!value.empty()) tosend += ",VAL:" + value;

    // std::cout<<"To send: " <<tosend<<"\n";

    // Send command and receive response
    ScopeLock lock(m_com);
    std::string resp = m_com->sendreceive(tosend, critical);
    /*
        // if LXICom in multiapp mode, sleep for 1sec
        std::shared_ptr<LXICom> lxi_com =
       std::dynamic_pointer_cast<LXICom>(m_com); if (lxi_com) { if
       (lxi_com->m_multiapp) {
                std::this_thread::sleep_for(std::chrono::seconds(1));
            }
        }
    */
    // Parse response
    if (resp.empty()) throw "DT54xx: No response :(";

    std::string retvalue;
    std::string cmdvalue;

    std::string token;
    std::stringstream ss(resp);
    while (std::getline(ss, token, ',')) {
        size_t seppos = token.find(':');
        // std::cout<<"Receive: "<<token<<"\n";
        if (seppos == std::string::npos) continue;  // Not a valid part
        if (token.substr(0, seppos) == "VAL") {     // This is the value part!
            retvalue = token.substr(seppos + 1);
        } else if (token.substr(0, seppos) ==
                   "#CMD") {  // This is the value part!
            cmdvalue = token.substr(seppos + 1);
        } else if (token.substr(0, seppos) == "#LOC") {
            throw std::runtime_error(
                "DTxxxxET: Power supply is in 'LOCAL' mode only, change to "
                "'REMOTE' to use this library");
        }
    }

    if (cmdvalue.empty())
        throw std::runtime_error("DTxxxxET: No CMD in return statement :(");

    if (cmdvalue == "ERR")
        throw std::runtime_error("DTxxxxET: CMD shows an error :(");

    return retvalue;

    // std::cout<<"success\n";
    // return "success";
}

double DT803xPs::checkPolarity(double input) {
    if (m_configPolarity) {
        if (m_output == Polarity::Negative && input > 0)
            throw std::runtime_error(
                "Specified positive output value for a power supply that only "
                "supports negative output.");
        if (m_output == Polarity::Positive && input < 0)
            throw std::runtime_error(
                "Specified negative output value for a power supply that only "
                "supports positive output.");
    }
    return std::fabs(input);
}

double DT803xPs::convertPolarity(double value) {
    return (m_output == Polarity::Negative) ? -value : value;
}

void DT803xPs::turnOn_ZC(unsigned channel) {
    if (m_maxChannels == 1 && channel != 1)
        throw std::runtime_error(
            "Set the channel to 1 for single channel power-supply");

    command(channel, "SET", "ZCADJ", "EN");
}

void DT803xPs::turnOff_ZC(unsigned channel) {
    if (m_maxChannels == 1 && channel != 1)
        throw std::runtime_error(
            "Set the channel to 1 for single channel power-supply");

    command(channel, "SET", "ZCADJ", "DIS");
}

void DT803xPs::run_ZC(unsigned channel) {
    if (m_maxChannels == 1 && channel != 1)
        throw std::runtime_error(
            "Set the channel to 1 for single channel power-supply");

    command(channel, "SET", "ZCDTC", "ON");
}
