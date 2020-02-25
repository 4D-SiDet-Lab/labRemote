#ifndef RIGOLDP832_H
#define RIGOLDP832_H

// ####################
// Rigol DP832 Source Meter
// Author: Timon Heim
// Date: April 2018
// Notes: USB
// ###################

#include <iostream>
#include <string>
#include <thread>
#include <chrono>

#include "IPowerSupply.h"

#include "SerialCom.h"

class RigolDP832 : public IPowerSupply {
    public:
        RigolDP832(std::string name);
        ~RigolDP832();

        virtual bool connect();

        virtual bool initialize();

        bool turnOn(unsigned channel);
        bool turnOff(unsigned channel);
        
        virtual std::string getCurrentStr(int channel = 0);
        virtual std::string getVoltageStr(int channel = 0);

        virtual bool setCurrent(double cur, int channel = 0);        
        virtual bool setVoltage(double volt, int channel = 0);        
        bool setVoltageCurrent(unsigned channel, float volt, float cur);        

    public:
        bool connect_usb(std::string dev);
        
    private:        
        SerialCom *m_com;

        bool send(std::string cmd);
        std::string receive(std::string cmd);

        std::chrono::milliseconds m_wait{200};

};

#endif

