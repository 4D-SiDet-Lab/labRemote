#include "Julabo.h"

#include "ChillerRegistry.h"
REGISTER_CHILLER(Julabo)

Julabo::Julabo(const std::string& name)
    : IChiller(name, {"Julabo"}) {}

void Julabo::init() {}

void Julabo::command(const std::string& cmd) {
    std::string response = m_com->sendreceive(cmd);
    std::cout << "Response: " << std::endl;
    std::cout << response << std::endl;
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
    return temp;
}

bool Julabo::getStatus() {
    std::string response = m_com->sendreceive("status");
    if (response == "01 MANUAL START" || response == "03 REMOTE START")
        return true;
    else if (response == "00 MANUAL STOP" || response == "02 REMOTE STOP")
        return false;
    else {
        logger(logDEBUG) << __PRETTY_FUNCTION__
                         << " -> Unexpected response: " << response;
        throw std::runtime_error("Unexpected response from chiller");
        return false;
    }
}

