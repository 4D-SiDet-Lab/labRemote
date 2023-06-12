#include "Julabo.h"

#include "ChillerRegistry.h"
REGISTER_CHILLER(Julabo)

Julabo::Julabo(const std::string& name)
    : IChiller(name, {"Julabo"}), m_convert(false) {}

void Julabo::init() { m_convert = !getTemperatureUnit(); }

void Julabo::command(const std::string& cmd) {
    std::string response = m_com->sendreceive(cmd);
    if (!response.empty()) {
        if (response[0] == '!')
            return;
        else if (response[0] == '?') {
            logger(logDEBUG)
                << __PRETTY_FUNCTION__
                << "-> Error in chiller on executing command '" << cmd << "'";
            throw std::runtime_error("Error in chiller");
        }
    }
    logger(logDEBUG) << __PRETTY_FUNCTION__
                     << "-> Chiller returned unexpected response to command '"
                     << cmd << "'";
    throw std::runtime_error("Unexpected response from chiller");
}

void Julabo::turnOn() { command("out_mode_05 1"); }

void Julabo::turnOff() { command("out_mode_05 1"); }

void Julabo::setTargetTemperature(float temp) {
    std::string cmd = "out_sp_00";
    if (m_convert) temp = ctof(temp);
    cmd.append(std::to_string(temp));
    command(cmd);
}

float Julabo::getTargetTemperature() {
    std::string response = m_com->sendreceive("in_sp_00");
    float temp;
    if (response.substr(0, 1) == "+")
        temp = std::stof(response.substr(1));
    else if (response.substr(0, 1) == "-")
        temp = -std::stof(response.substr(1));
    else {
        logger(logDEBUG) << __PRETTY_FUNCTION__
                         << " -> Unexpected response: " << response;
        throw std::runtime_error("Unexpected response from chiller");
    }
    if (m_convert) temp = ftoc(temp);
    return temp;
}

float Julabo::measureTemperature() {
    std::string response = m_com->sendreceive("in_pv_00");
    float temp;
    if (response.substr(0, 1) == "+")
        temp = std::stof(response.substr(1));
    else if (response.substr(0, 1) == "-")
        temp = -std::stof(response.substr(1));
    else {
        logger(logDEBUG) << __PRETTY_FUNCTION__
                         << " -> Unexpected response: " << response;
        throw std::runtime_error("Unexpected response from chiller");
    }
    if (m_convert) temp = ftoc(temp);
    return temp;
}

float Julabo::measurePressure() {
    std::string response = m_com->sendreceive("RP");
    float press;
    if (response.substr(0, 1) == "+")
        press = std::stof(response.substr(1));
    else if (response.substr(0, 1) == "-")
        press = -std::stof(response.substr(1));
    else {
        logger(logDEBUG) << __PRETTY_FUNCTION__
                         << " -> Unexpected response: " << response;
        throw std::runtime_error("Unexpected response from chiller");
    }
    if (m_convert) press = ftoc(press);
    return press;
}

float Julabo::measureFlow() {
    std::string response = m_com->sendreceive("RL");
    float flow;
    if (response.substr(0, 1) == "+")
        flow = std::stof(response.substr(1));
    else if (response.substr(0, 1) == "-")
        flow = -std::stof(response.substr(1));
    else {
        logger(logDEBUG) << __PRETTY_FUNCTION__
                         << " -> Unexpected response: " << response;
        throw std::runtime_error("Unexpected response from chiller");
    }
    if (m_convert) flow = ftoc(flow);
    return flow;
}

bool Julabo::getStatus() {
    std::string response = m_com->sendreceive("status");
    if (response == "1")
        return true;
    else if (response == "0")
        return false;
    else {
        logger(logDEBUG) << __PRETTY_FUNCTION__
                         << " -> Unexpected response: " << response;
        throw std::runtime_error("Unexpected response from chiller");
        return false;
    }
}

std::string Julabo::getFaultStatus() { return m_com->sendreceive("RF"); }

bool Julabo::getTemperatureUnit() {
    std::string response = m_com->sendreceive("RU");
    if (response == "C")
        return true;
    else if (response == "F")
        return false;
    else {
        logger(logDEBUG) << __PRETTY_FUNCTION__
                         << " -> Unexpected response: " << response;
        throw std::runtime_error("Unexpected response from chiller");
    }
}
