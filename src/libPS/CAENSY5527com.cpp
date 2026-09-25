#include "CAENSY5527com.h"

#include <stdio.h>
#include <stdlib.h>
#include <sys/file.h>
#include <unistd.h>

#include <algorithm>
#include <fstream>
#include <iostream>
#include <thread>

#include "Logger.h"
#include "time.h"

#ifndef UNIX
#define UNIX
#endif

#include "CAENHVWrapper.h"

// Register power supply
#include "PowerSupplyRegistry.h"
REGISTER_POWERSUPPLY(CAENSY5527com)

CAENSY5527com::CAENSY5527com(const std::string &name)
    : IPowerSupply(name, {"SY5527", "SY5527LC"}) {}

void CAENSY5527com::setConfiguration(const nlohmann::json &config) {
    if (config.contains("num_serial")) num_serial = config["num_serial"];
    if (config["communication"].contains("ip_address"))
        ip_address = config["communication"]["ip_address"];
    if (config.contains("name")) name = config["name"];

    if (name.find("HV") != std::string::npos) isHV = true;
    if (name.find("LV") != std::string::npos) isHV = false;

    logger(logINFO) << "num_serial: " << num_serial;
    logger(logINFO) << "ip_address: " << ip_address;

    IPowerSupply::setConfiguration(config);
    srand(time(NULL));
    ping();
}

bool CAENSY5527com::ping() { return std::stoi(sendCommand("ping()")); }

void CAENSY5527com::log_out() {
    return;  // do nothing
}

void CAENSY5527com::reset() {
    return;  // do nothing
}

void CAENSY5527com::turnOn(unsigned channel) {
    sendCommand("turnOn(" + std::to_string(channel) + ")");
}

void CAENSY5527com::turnOff(unsigned channel) {
    sendCommand("turnOff(" + std::to_string(channel) + ")");
}

bool CAENSY5527com::isOn(unsigned channel) {
    return std::stoi(sendCommand("isOn(" + std::to_string(channel) + ")"));
}

std::string CAENSY5527com::identify() { return sendCommand("identify()"); }

void CAENSY5527com::setCurrentLevel(double cur, unsigned channel) {
    sendCommand("setCurrentLevel(" + std::to_string(cur) + "," +
                std::to_string(channel) + ")");
}

double CAENSY5527com::getCurrentLevel(unsigned channel) {
    return std::stod(
        sendCommand("getCurrentLevel(" + std::to_string(channel) + ")"));
}

void CAENSY5527com::setCurrentProtect(double maxcur, unsigned channel) {
    sendCommand("setCurrentProtect(" + std::to_string(maxcur) + "," +
                std::to_string(channel) + ")");
}

double CAENSY5527com::getCurrentProtect(unsigned channel) {
    return std::stod(
        sendCommand("getCurrentProtect(" + std::to_string(channel) + ")"));
}

double CAENSY5527com::measureCurrent(unsigned channel) {
    return std::stod(
        sendCommand("measureCurrent(" + std::to_string(channel) + ")"));
}

void CAENSY5527com::setVoltageLevel(double volt, unsigned channel) {
    sendCommand("setVoltageLevel(" + std::to_string(volt) + "," +
                std::to_string(channel) + ")");
}

double CAENSY5527com::getVoltageLevel(unsigned channel) {
    return std::stod(
        sendCommand("getVoltageLevel(" + std::to_string(channel) + ")"));
}

void CAENSY5527com::setVoltageProtect(double maxvolt, unsigned channel) {
    sendCommand("setVoltageProtect(" + std::to_string(maxvolt) + "," +
                std::to_string(channel) + ")");
}

double CAENSY5527com::getVoltageProtect(unsigned channel) {
    return std::stod(
        sendCommand("getVoltageProtect(" + std::to_string(channel) + ")"));
}

void CAENSY5527com::setVoltageUnder(double minvolt, unsigned channel) {
    sendCommand("setVoltageUnder(" + std::to_string(minvolt) + "," +
                std::to_string(channel) + ")");
}

double CAENSY5527com::getVoltageUnder(unsigned channel) {
    return std::stod(
        sendCommand("getVoltageUnder(" + std::to_string(channel) + ")"));
}

double CAENSY5527com::measureVoltage(unsigned channel) {
    return std::stod(
        sendCommand("measureVoltage(" + std::to_string(channel) + ")"));
}

std::string CAENSY5527com::sendCommand(std::string command) {
    std::string result = sendCommand_try(command);
    while (result == "ERROR") result = sendCommand_try(command);
    return result;
}

std::string CAENSY5527com::sendCommand_try(std::string command) {
    int command_id = rand() % 100000000;  // 8-digit random command id
    std::string command_file_s =
        "CAEN_dev_" + ip_address + "_" + std::to_string(num_serial) + "_" +
        std::to_string(getpid()) + "_" + std::to_string(command_id) + ".txt";
    std::ofstream file_out;
    file_out.open(command_file_s.c_str(), std::ios::app);
    file_out << ip_address << " " << num_serial << " " << command_id << " "
             << command << " " << (isHV ? "true" : "false") << " ===>\n";
    file_out.flush();
    file_out.close();

    // now wait a bit and read the result back
    std::string line;
    bool valid_result = false;
    auto start_time = std::chrono::high_resolution_clock::now();
    while (!valid_result) {
        logger(logDEBUG) << "Searching for device file for command result...";
        std::this_thread::sleep_for(std::chrono::milliseconds(5));
        std::ifstream file_in(("OUT_" + command_file_s).c_str());
        auto end_time = std::chrono::high_resolution_clock::now();
        auto duration_time =
            std::chrono::duration_cast<std::chrono::milliseconds>(end_time -
                                                                  start_time);
        if (duration_time.count() > 60000) {
            file_in.close();
            logger(logINFO) << "Waited for more than 1 minute for the result, "
                               "give up and try again";
            return "ERROR";  // too long, something stuck, exit the program
        }
        if (!file_in.good()) {
            file_in.close();
            continue;
        }
        if (file_in.is_open()) {
            while (std::getline(file_in, line)) {
                logger(logDEBUG) << "Check line: " << line;
                if (line.find(std::to_string(command_id)) !=
                    std::string::npos) {
                    if (line.substr(line.size() - 4) == "===>") continue;
                    valid_result = true;
                    break;
                }
            }
            file_in.close();
        }
    }
    // now get the information from the result line
    std::string result = line.substr(line.find("===>") + 4);
    logger(logDEBUG) << "Found result line: " << line;
    logger(logDEBUG) << "Found result: " << result;

    // now delete the command file
    // remove(command_file_s.c_str());
    remove(("OUT_" + command_file_s).c_str());

    return result;
}
