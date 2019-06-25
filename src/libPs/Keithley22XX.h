#ifndef KEITHLEY22XX_H
#define KEITHLEY22XX_H

// ####################
// Keithley Source Meter
// Author: Timon Heim
// Date: Aug 2017
// Notes: Assuming Prologix GPIB to USB
// ###################

#include <iostream>
#include <string>
#include <thread>
#include <chrono>
#include <iomanip>
#include <sstream>
#include <array>

#include "SerialCom.h"
#include "GenericPs.h"

enum class KeithleyMode {
    VOLTAGE,
    CURRENT
};

class Keithley22XX : public GenericPs{
    public:
        Keithley22XX(std::string dev, unsigned addr);
        ~Keithley22XX();

        void init();
        void turnOn();
        void turnOff();
        bool isOn();

        void turnOn(unsigned int channel);
        void turnOff(unsigned int channel);
        bool isOn(unsigned int channel);

        void setCurrent(double cur, unsigned int channel);
	std::string getCurrent(unsigned int channel);
	std::string getVoltage(unsigned int channel);
        void setVoltage(double volt, unsigned int channel);

        void setCurrent(double cur) {this->setCurrent(cur, 0);}
	std::string getCurrent()  {return this->getCurrent(0);}
	std::string getVoltage()  {return this->getVoltage(0);}
        void setVoltage(double volt) {this->setVoltage(volt, 0);}

    private:
        SerialCom *m_com;
        unsigned m_addr;

	std::array<double,3> m_volt;
	std::array<double,3> m_cur;


        void send(std::string cmd);
        std::string receive(std::string cmd);

        std::chrono::milliseconds m_wait{200};
        
        template <typename T>
            std::string to_string_with_precision(const T a_value, const int n = 6)
            {
                std::ostringstream out;
                out << std::setprecision(n) << a_value;
                return out.str();

            }
};

#endif

