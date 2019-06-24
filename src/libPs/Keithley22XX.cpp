#include "Keithley22XX.h"

#include <algorithm>
#include "Logger.h"

Keithley22XX::Keithley22XX(std::string dev, unsigned addr) {
    m_com = new SerialCom(dev, B9600); // 115200);
    m_addr = addr;
    m_com->write("++auto 0\n\r");
}

Keithley22XX::~Keithley22XX() {
    delete m_com;
}

// TODO send/receive should be in prologix class
void Keithley22XX::send(std::string cmd) {
//    m_com->write("++addr " + std::to_string(m_addr) + "\n\r");
    logger(logDEBUG2) << __PRETTY_FUNCTION__ << " -> Sending: " << cmd;
    cmd += "\r\n";
    m_com->write(cmd);
    std::this_thread::sleep_for(std::chrono::milliseconds(m_wait));
}

std::string Keithley22XX::receive(std::string cmd) {
//    m_com->write("++addr " + std::to_string(m_addr) + "\n\r");
    logger(logDEBUG2) << __PRETTY_FUNCTION__ << " -> Sending: " << cmd;
    cmd += "\r\n";
    m_com->write(cmd);
    m_com->write("++read eoi\n\r");
    std::this_thread::sleep_for(std::chrono::milliseconds(m_wait));
    std::string buf;
    m_com->read(buf);
    logger(logDEBUG2) << __PRETTY_FUNCTION__ << " -> Received: " << buf;
    return buf;
}

void Keithley22XX::init() {
    // Check if the PS is connected
    std::cout << "Started init" << std::endl;
    std::string idn=this->receive("*IDN?");
    idn.erase(std::find_if(idn.rbegin(), idn.rend(), [](int ch) {
                return !std::isspace(ch);
                }).base(), idn.end());

    if(idn.find("Keithley instruments, 2231A-30-3")==std::string::npos)
        throw std::domain_error("Unknown power supply: "+idn);
    this->send("SYST:REM");
    //this->send("APP:VOLT volt,0,0");
    this->send("OUTP:ALL 0");

    // Prepare everything else
//    this->send("*RST");
//    this->send(":TRIGGER:COUNT 1");
//    this->send(":FORMAT:ELEMENTS TIME,VOLT,CURR");
//    this->send(":SYST:BEEP:STAT OFF");//disable beep
    return;
}

void Keithley22XX::turnOn() {
    this->send("OUTPUT ON");
}

void Keithley22XX::turnOff() {
    this->send("OUTPUT OFF");
}

std::string Keithley22XX::getCurrent() {return std::string("Testing getCurrent");}
std::string Keithley22XX::getVoltage() {return std::string("Testing getVoltage");}

void Keithley22XX::setCurrent(double cur) {
	this->send("APP:CURR " + std::to_string(cur) + ",0,0");
}

void Keithley22XX::setVoltage(double volt) {
	this->send("APP:VOLT " + std::to_string(volt) + ",0,0");
}

/*
void Keithley22XX::setSource(enum KeithleyMode mode, double range, double value) {
    switch (mode) {
        case KeithleyMode::VOLTAGE:
            this->send(":SOURCE:FUNC VOLT");
            this->send(":SOURCE:VOLT:RANGE " + to_string_with_precision<double>(range, 8));
            this->send(":SOURCE:VOLT " + to_string_with_precision<double>(value, 8));
            break;
        case KeithleyMode::CURRENT:
	  std::cout << "First try" << std::endl;
            this->send(":SOURCE:FUNC CURR");
	  std::cout << "Second try" << std::endl;
            this->send(":SOURCE:CURR:RANGE " + to_string_with_precision<double>(range, 8));
            this->send(":SOURCE:CURR " + to_string_with_precision<double>(value, 8));
            break;
        default:
            logger(logERROR) << __PRETTY_FUNCTION__ << " : Unknown mode!";
            break;
    }
}

void Keithley22XX::setSense(enum KeithleyMode mode, double range, double protection) {
    switch (mode) {
        case KeithleyMode::VOLTAGE:
            this->send(":SENSE:FUNC \"VOLT\"");
            this->send(":SENSE:VOLT:PROTECTION " + std::to_string(protection));
            this->send(":SENSE:VOLT:RANGE " + std::to_string(range));
            this->send(":FORMAT:ELEMENTS VOLT");
            break;
        case KeithleyMode::CURRENT:
            this->send(":SENSE:FUNC \"CURR\"");
            this->send(":SENSE:CURR:PROTECTION " + std::to_string(protection));
            this->send(":SENSE:CURR:RANGE " + std::to_string(range));
            this->send(":FORMAT:ELEMENTS CURR");
            break;
        default:
            logger(logERROR) << __PRETTY_FUNCTION__ << " : Unknown mode!";
            break;
    }
}

std::string Keithley22XX::sense(enum KeithleyMode mode) 
{
    if(!isOn()) return "0";

    switch (mode)
    {
        case KeithleyMode::VOLTAGE:
            this->send(":SENSE:FUNC \"VOLT\"");
            this->send(":FORMAT:ELEMENTS VOLT");
            break;
        case KeithleyMode::CURRENT:
            this->send(":SENSE:FUNC \"CURR\"");
            this->send(":FORMAT:ELEMENTS CURR");
            break;
        default:
            logger(logERROR) << __PRETTY_FUNCTION__ << " : Unknown mode!";
            break;
    }

    return this->receive(":READ?").substr(0, 13);
}

void Keithley22XX::setCompl(enum KeithleyMode mode, double protection) {
    switch (mode) {
        case KeithleyMode::VOLTAGE:
            this->send(":SENSE:VOLT:PROTECTION " + std::to_string(protection));
            break;

        case KeithleyMode::CURRENT:
            this->send(":SENSE:CURRENT:PROTECTION " + std::to_string(protection));
            break;
    }
}
*/

bool Keithley22XX::isOn() {
    return std::stoi(this->receive("OUTPUT:STAT?"))==1;
}

