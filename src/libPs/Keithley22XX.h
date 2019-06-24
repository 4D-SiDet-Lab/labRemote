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

        void setCurrent(double cur);
	std::string getCurrent();
	std::string getVoltage();
	std::string volt;//="APP:VOLT 3,0,0";
        void setVoltage(double volt);
	std::string curr;//="APP:CURR 1,0,0";
//        void setCompl(enum KeithleyMode, double protection);


    private:
        SerialCom *m_com;
        unsigned m_addr;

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

