#include "Fluke8842.h"

#include "IMeter.h"
#include "Logger.h"
#include "MeterRegistry.h"
#include "ScopeLock.h"
REGISTER_METER(Fluke8842)

Fluke8842::Fluke8842(const std::string& name) : IMeter(name, {"Fluke8842"}) {}

bool Fluke8842::ping(unsigned dev) {
    std::string result = "";
    if (dev == 0) {
        logger(logDEBUG) << "ping the multimeter.....";
        result = this->sendreceive("G7");
        logger(logDEBUG) << "last error message in buffer :" << result;
    } else {
        throw std::runtime_error("Other channels not implemented! ");
    }
    return !result.empty();
}

std::string Fluke8842::identify() {
    std::string idn = this->sendreceive("G8");

    if (idn == "+1.0071E+21") {
        // The version of this model at LBNL does not respond to the G8 command,
        // hence hardcode model here
        logger(logINFO) << "In your specific model of power supply, G8 command "
                           "does not work, by-passing it";
        // reset PS otherwise it gets stuck
        this->reset();
        idn = "FLUKE,8842A";
    }

    return idn;
}

void Fluke8842::reset() {
    logger(logDEBUG) << __PRETTY_FUNCTION__ << " -> Initialising: ";
    this->send("*");
}

std::string Fluke8842::GetMode() { return this->sendreceive("G0"); }

void Fluke8842::send(std::string cmd) {
    logger(logDEBUG2) << __PRETTY_FUNCTION__ << " -> Sending: " << cmd;
    m_com->send(cmd);
    std::this_thread::sleep_for(std::chrono::milliseconds(m_wait));
}

std::string Fluke8842::sendreceive(std::string cmd) {
    logger(logDEBUG2) << __PRETTY_FUNCTION__ << " -> Sending: " << cmd;
    m_com->send(cmd);
    std::this_thread::sleep_for(std::chrono::milliseconds(m_wait));
    std::string buf = m_com->receive();
    logger(logDEBUG2) << __PRETTY_FUNCTION__ << " -> Received: " << buf;
    return buf;
}

std::string Fluke8842::GetValue() { return this->sendreceive("?"); }

double Fluke8842::measureDCV(unsigned channel) {
    ScopeLock lock(m_com);
    std::string CurrentMode = this->GetMode();
    if (CurrentMode != "1012") {
        logger(logDEBUG2) << "Current Mode is " + CurrentMode +
                                 ", Reset the meter to 1012";
        this->reset();
        this->SetMode(FlukeMode::VOLTAGEDC);
    }

    if (channel > 0)  // use scanner card; not implemented for Fluke 45
        std::cerr << "Unimplemented channel number: " << channel << std::endl;
    return std::stod(this->GetValue());
}

double Fluke8842::measureDCI(unsigned channel) {
    ScopeLock lock(m_com);
    std::string CurrentMode = this->GetMode();
    if (CurrentMode != "5012") {
        logger(logDEBUG2) << "Current Mode is " + CurrentMode +
                                 ", Reset the meter to 5012";
        this->reset();
        this->SetMode(FlukeMode::CURRENTDC);
    }

    if (channel > 0)  // use scanner card; not implemented for Fluke 45
        std::cerr << "Unimplemented channel number: " << channel << std::endl;

    std::string val = this->GetValue();
    return std::stod(val);
}

double Fluke8842::measureRES(unsigned channel, bool use4w) {
    ScopeLock lock(m_com);
    std::string CurrentMode = this->GetMode();
    if (use4w) {
        if (CurrentMode != "4012") {
            logger(logDEBUG2) << "Current Mode is " + CurrentMode +
                                     ", Reset the meter to 4012";
            this->reset();
            this->SetMode(FlukeMode::FOHMS);
        }
    } else if (CurrentMode != "3012") {
        logger(logDEBUG2) << "Current Mode is " + CurrentMode +
                                 ", Reset the meter to 3012";
        this->reset();
        this->SetMode(FlukeMode::OHMS);
    }

    if (channel > 0)  // use scanner card; not implemented for Fluke 8842
        std::cerr << "Unimplemented channel number: " << channel << std::endl;

    std::string val = this->GetValue();
    return std::stod(val);
}

double Fluke8842::measureCAP(unsigned channel) {
    std::cerr << "Unable to measure capacitance by Fluke 8842, exit. "
              << std::endl;
    return -1.00;
}

void Fluke8842::SetMode(enum FlukeMode mode) {
    switch (mode) {
        case FlukeMode::VOLTAGEDC:
            this->send("F1 R0 S1 T2");
            break;
        case FlukeMode::CURRENTDC:
            this->send("F5 R0 S1 T2");
            break;
        case FlukeMode::OHMS:
            this->send("F3 R0 S1 T2");
            break;
        case FlukeMode::FOHMS:
            this->send("F4 R0 S1 T2");
            break;
        default:
            logger(logERROR) << __PRETTY_FUNCTION__ << " : Unknown mode!";
            break;
    }
}

void Fluke8842::checkCompatibilityList() {
    std::string idn = identify();

    // get list of models
    std::vector<std::string> models = IMeter::getListOfModels();

    if (models.empty()) {
        logger(logINFO) << "No model identifier implemented for this power "
                           "supply. No check is performed.";
        return;
    }

    std::string idn_lower = idn;
    std::transform(idn_lower.begin(), idn_lower.end(), idn_lower.begin(),
                   [](unsigned char c) { return std::tolower(c); });

    std::size_t pos = idn_lower.find("fluke");
    if (pos == std::string::npos) {
        logger(logERROR) << "Not a fluke meter: " << idn;
        throw std::runtime_error("Not a fluke meter: " + idn);
    }
    std::string brand = idn_lower.substr(pos, 5);
    std::string type = idn_lower.substr(pos + 6, 4);

    for (const std::string& model : models) {
        std::string model_lower = model;
        std::transform(model_lower.begin(), model_lower.end(),
                       model_lower.begin(),
                       [](unsigned char c) { return std::tolower(c); });

        if (model_lower.find(brand) != std::string::npos &&
            model_lower.find(type) != std::string::npos)
            return;
    }

    logger(logERROR) << "Unknown meter: " << idn;
    throw std::runtime_error("Unknown meter: " + idn);
}
