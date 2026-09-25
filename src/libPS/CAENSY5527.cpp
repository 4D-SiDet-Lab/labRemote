#include "CAENSY5527.h"

#include <stdio.h>
#include <stdlib.h>

#include <algorithm>
#include <thread>

#include "Logger.h"
#include "time.h"

#ifndef UNIX
#define UNIX
#endif

#include "CAENHVWrapper.h"

// Register power supply
#include "PowerSupplyRegistry.h"
REGISTER_POWERSUPPLY(CAENSY5527)

CAENSY5527::CAENSY5527(const std::string &name)
    : IPowerSupply(name, {"SY5527", "SY5527LC"}) {}

void CAENSY5527::setConfiguration(const nlohmann::json &config) {
    if (config.contains("num_serial")) num_serial = config["num_serial"];
    if (config["communication"].contains("ip_address"))
        ip_address = config["communication"]["ip_address"];
    if (config["communication"].contains("username"))
        username = config["communication"]["username"];
    if (config["communication"].contains("password"))
        password = config["communication"]["password"];
    if (config.contains("name")) name = config["name"];

    if (name.find("HV") != std::string::npos) isHV = true;
    if (name.find("LV") != std::string::npos) isHV = false;

    logger(logINFO) << "num_serial: " << num_serial;
    logger(logINFO) << "ip_address: " << ip_address;

    IPowerSupply::setConfiguration(config);
    srand(time(NULL));

    ping();
    reset();
}

bool CAENSY5527::ping() {
    auto start = std::chrono::high_resolution_clock::now();
    int ret = CAENHV_InitSystem(
        SY5527, LINKTYPE_TCPIP, (char *)ip_address.c_str(),
        (char *)username.c_str(), (char *)password.c_str(), &handle);

    while (CAENHV_OK != ret) {
        auto finish_this = std::chrono::high_resolution_clock::now();
        std::chrono::duration<double> elapsed_this = finish_this - start;
        if (elapsed_this.count() > 300) {
            logger(logINFO)
                << "WARNING! Spent more than 5 minutes in ping(). Give up now.";
            return false;  // more than 5 minutes trying, give up
        }

        int sleep_time = 200 + rand() % 500;
        logger(logDEBUG) << "WARNING! CAENHV_InitSystem return: " << ret
                         << ", wait " << sleep_time << "ms and ping again..";
        std::this_thread::sleep_for(std::chrono::milliseconds(sleep_time));
        if (CAENHV_LOGINFAILED == ret) log_out();

        ret = CAENHV_InitSystem(
            SY5527, LINKTYPE_TCPIP, (char *)ip_address.c_str(),
            (char *)username.c_str(), (char *)password.c_str(), &handle);
    }

    std::this_thread::sleep_for(std::chrono::milliseconds(20));

    auto finish = std::chrono::high_resolution_clock::now();
    std::chrono::duration<double> elapsed = finish - start;
    logger(logINFO) << "PING SY5527 successful, time used: "
                    << elapsed.count() * 1000.0 << " ms";

    return true;
}

void CAENSY5527::log_out() {
    int ret = CAENHV_DeinitSystem(handle);
    if (CAENHV_OK != ret)
        logger(logDEBUG) << "WARNING! CAENHV_DeinitSystem return: " << ret
                         << ", error: " << CAENHV_GetError(handle);
    std::this_thread::sleep_for(std::chrono::milliseconds(20));
    handle = -1;
}

void CAENSY5527::reset() {
    unsigned short NrOfSlot;
    unsigned short *NrOfChList;
    char *ModelList;
    char *DescriptionList;
    unsigned short *SerNumList;
    unsigned char *FmwRelMinList;
    unsigned char *FmwRelMaxList;

    int ret = CAENHV_GetCrateMap(handle, &NrOfSlot, &NrOfChList, &ModelList,
                                 &DescriptionList, &SerNumList, &FmwRelMinList,
                                 &FmwRelMaxList);
    if (CAENHV_OK != ret)
        logger(logINFO) << "WARNING! CAENHV_GetCrateMap return: " << ret
                        << ", error: " << CAENHV_GetError(handle);
    for (int idx = 0; idx < NrOfSlot; idx++) {
        if (SerNumList[idx] == num_serial) idx_slot = idx;
    }
    logger(logINFO) << "CAEN board with serial number " << num_serial
                    << " is in slot " << idx_slot;

    logger(logDEBUG) << "NrOfSlot: " << NrOfSlot;
    logger(logDEBUG) << "NrOfChList: ";
    for (int idx = 0; idx < NrOfSlot; idx++)
        logger(logDEBUG) << NrOfChList[idx] << " ";
    logger(logDEBUG) << "ModelList: " << ModelList;
    logger(logDEBUG) << "DescriptionList: " << DescriptionList;
    logger(logDEBUG) << "SerNumList: ";
    for (int idx = 0; idx < NrOfSlot; idx++)
        logger(logDEBUG) << SerNumList[idx] << " ";
}

void CAENSY5527::turnOn(unsigned channel) {
    unsigned long On = 1;
    unsigned short channel_ = channel;
    int ret = CAENHV_SetChParam(handle, idx_slot, "Pw", 1, &channel_, &On);
    while (CAENHV_OK != ret) {
        int sleep_time = 1 + rand() % 10;
        logger(logINFO) << "CAEN busy, returned: " << ret << ", wait "
                        << sleep_time << "ms and try again..";
        std::this_thread::sleep_for(std::chrono::milliseconds(sleep_time));
        if (!ping()) return;
        ret = CAENHV_SetChParam(handle, idx_slot, "Pw", 1, &channel_, &On);
    }
}

void CAENSY5527::turnOff(unsigned channel) {
    unsigned long On = 0;
    unsigned short channel_ = channel;
    int ret = CAENHV_SetChParam(handle, idx_slot, "Pw", 1, &channel_, &On);
    while (CAENHV_OK != ret) {
        int sleep_time = 1 + rand() % 10;
        logger(logINFO) << "CAEN busy, returned: " << ret << ", wait "
                        << sleep_time << "ms and try again..";
        std::this_thread::sleep_for(std::chrono::milliseconds(sleep_time));
        if (!ping()) return;
        ret = CAENHV_SetChParam(handle, idx_slot, "Pw", 1, &channel_, &On);
    }
}

bool CAENSY5527::isOn(unsigned channel) {
    unsigned long On = 1;
    unsigned short channel_ = channel;
    int ret = CAENHV_GetChParam(handle, idx_slot, "Pw", 1, &channel_, &On);
    while (CAENHV_OK != ret) {
        int sleep_time = 1 + rand() % 10;
        logger(logINFO) << "CAEN busy, returned: " << ret << ", wait "
                        << sleep_time << "ms and try again..";
        std::this_thread::sleep_for(std::chrono::milliseconds(sleep_time));
        if (!ping()) return true;
        ret = CAENHV_GetChParam(handle, idx_slot, "Pw", 1, &channel_, &On);
    }
    return On == 1;
}

std::string CAENSY5527::identify() {
    char temp[100];
    int ret = CAENHV_GetSysProp(handle, "ModelName", temp);
    if (CAENHV_OK != ret)
        logger(logINFO) << "WARNING! CAENHV_GetSysProp return: " << ret
                        << ", error: " << CAENHV_GetError(handle);

    return temp;
}

void CAENSY5527::setCurrentLevel(double cur, unsigned channel) {
    unsigned short channel_ = channel;
    float cur_ = isHV ? 1000000.0 * cur : cur;  // in unit of A
    int ret = CAENHV_SetChParam(handle, idx_slot, "I0Set", 1, &channel_, &cur_);
    while (CAENHV_OK != ret) {
        int sleep_time = 1 + rand() % 10;
        logger(logINFO) << "CAEN busy, returned: " << ret << ", wait "
                        << sleep_time << "ms and try again..";
        std::this_thread::sleep_for(std::chrono::milliseconds(sleep_time));
        if (!ping()) return;
        ret = CAENHV_SetChParam(handle, idx_slot, "I0Set", 1, &channel_, &cur_);
    }
}

double CAENSY5527::getCurrentLevel(unsigned channel) {
    float result = 0;
    unsigned short channel_ = channel;
    int ret =
        CAENHV_GetChParam(handle, idx_slot, "I0Set", 1, &channel_, &result);
    while (CAENHV_OK != ret) {
        int sleep_time = 1 + rand() % 10;
        logger(logINFO) << "CAEN busy, returned: " << ret << ", wait "
                        << sleep_time << "ms and try again..";
        std::this_thread::sleep_for(std::chrono::milliseconds(sleep_time));
        if (!ping()) return 0;
        ret =
            CAENHV_GetChParam(handle, idx_slot, "I0Set", 1, &channel_, &result);
    }
    return isHV ? result / 1000000.0 : result;  // in unit of A
}

void CAENSY5527::setCurrentProtect(double maxcur, unsigned channel) {
    setCurrentLevel(maxcur, channel);
}

double CAENSY5527::getCurrentProtect(unsigned channel) {
    return getCurrentLevel(channel);
}

double CAENSY5527::measureCurrent(unsigned channel) {
    float result = 0;
    unsigned short channel_ = channel;
    int ret =
        CAENHV_GetChParam(handle, idx_slot, "IMon", 1, &channel_, &result);
    while (CAENHV_OK != ret) {
        int sleep_time = 1 + rand() % 10;
        logger(logINFO) << "CAEN busy, returned: " << ret << ", wait "
                        << sleep_time << "ms and try again..";
        std::this_thread::sleep_for(std::chrono::milliseconds(sleep_time));
        if (!ping()) return 0;
        ret =
            CAENHV_GetChParam(handle, idx_slot, "IMon", 1, &channel_, &result);
    }
    return isHV ? result / 1000000.0 : result;
}

void CAENSY5527::setVoltageLevel(double volt, unsigned channel) {
    unsigned short channel_ = channel;

    if (!isHV) {  // only works for LV boards
        double ovv = getVoltageProtect(channel);
        double unv = getVoltageUnder(channel);
        if (volt > ovv) setVoltageProtect(volt * 1.2, channel);
        if (volt < unv) setVoltageUnder(volt * 0.8, channel);
        ovv = getVoltageProtect(channel);
        unv = getVoltageUnder(channel);
        if (volt > ovv)
            logger(logINFO)
                << "WARNING! trying to setVoltageLevel higher than ovv = "
                << ovv;
        if (volt < unv)
            logger(logINFO)
                << "WARNING! trying to setVoltageLevel lower than unv = "
                << unv;
    }
    float volt_ = std::fabs(volt);
    int ret =
        CAENHV_SetChParam(handle, idx_slot, "V0Set", 1, &channel_, &volt_);
    while (CAENHV_OK != ret) {
        int sleep_time = 1 + rand() % 10;
        logger(logINFO) << "CAEN busy, returned: " << ret << ", wait "
                        << sleep_time << "ms and try again..";
        std::this_thread::sleep_for(std::chrono::milliseconds(sleep_time));
        if (!ping()) return;
        ret =
            CAENHV_SetChParam(handle, idx_slot, "V0Set", 1, &channel_, &volt_);
    }
}

double CAENSY5527::getVoltageLevel(unsigned channel) {
    float result = 0;
    unsigned short channel_ = channel;
    int ret =
        CAENHV_GetChParam(handle, idx_slot, "V0Set", 1, &channel_, &result);
    while (CAENHV_OK != ret) {
        int sleep_time = 1 + rand() % 10;
        logger(logINFO) << "CAEN busy, returned: " << ret << ", wait "
                        << sleep_time << "ms and try again..";
        std::this_thread::sleep_for(std::chrono::milliseconds(sleep_time));
        if (!ping()) return 0;
        ret =
            CAENHV_GetChParam(handle, idx_slot, "V0Set", 1, &channel_, &result);
    }
    return result;
}

void CAENSY5527::setVoltageProtect(double maxvolt, unsigned channel) {
    unsigned short channel_ = channel;
    float maxvolt_ = std::fabs(maxvolt);
    int ret =
        CAENHV_SetChParam(handle, idx_slot, "OVVThr", 1, &channel_, &maxvolt_);
    while (CAENHV_OK != ret) {
        int sleep_time = 1 + rand() % 10;
        logger(logINFO) << "CAEN busy, returned: " << ret << ", wait "
                        << sleep_time << "ms and try again..";
        std::this_thread::sleep_for(std::chrono::milliseconds(sleep_time));
        if (!ping()) return;
        ret = CAENHV_SetChParam(handle, idx_slot, "OVVThr", 1, &channel_,
                                &maxvolt_);
    }
}

double CAENSY5527::getVoltageProtect(unsigned channel) {
    float result = 0;
    unsigned short channel_ = channel;
    int ret =
        CAENHV_GetChParam(handle, idx_slot, "OVVThr", 1, &channel_, &result);
    while (CAENHV_OK != ret) {
        int sleep_time = 1 + rand() % 10;
        logger(logINFO) << "CAEN busy, returned: " << ret << ", wait "
                        << sleep_time << "ms and try again..";
        std::this_thread::sleep_for(std::chrono::milliseconds(sleep_time));
        if (!ping()) return 0;
        ret = CAENHV_GetChParam(handle, idx_slot, "OVVThr", 1, &channel_,
                                &result);
    }
    return result;
}

void CAENSY5527::setVoltageUnder(double minvolt, unsigned channel) {
    unsigned short channel_ = channel;
    float minvolt_ = minvolt;
    int ret =
        CAENHV_SetChParam(handle, idx_slot, "UNVThr", 1, &channel_, &minvolt_);
    while (CAENHV_OK != ret) {
        int sleep_time = 1 + rand() % 10;
        logger(logINFO) << "CAEN busy, returned: " << ret << ", wait "
                        << sleep_time << "ms and try again..";
        std::this_thread::sleep_for(std::chrono::milliseconds(sleep_time));
        if (!ping()) return;
        ret = CAENHV_SetChParam(handle, idx_slot, "UNVThr", 1, &channel_,
                                &minvolt_);
    }
}

double CAENSY5527::getVoltageUnder(unsigned channel) {
    float result = 0;
    unsigned short channel_ = channel;
    int ret =
        CAENHV_GetChParam(handle, idx_slot, "UNVThr", 1, &channel_, &result);
    while (CAENHV_OK != ret) {
        int sleep_time = 1 + rand() % 10;
        logger(logINFO) << "CAEN busy, returned: " << ret << ", wait "
                        << sleep_time << "ms and try again..";
        std::this_thread::sleep_for(std::chrono::milliseconds(sleep_time));
        if (!ping()) return 0;
        ret = CAENHV_GetChParam(handle, idx_slot, "UNVThr", 1, &channel_,
                                &result);
    }
    return result;
}

double CAENSY5527::measureVoltage(unsigned channel) {
    float result = 0;
    unsigned short channel_ = channel;
    int ret =
        CAENHV_GetChParam(handle, idx_slot, "VMon", 1, &channel_, &result);
    while (CAENHV_OK != ret) {
        int sleep_time = 1 + rand() % 10;
        logger(logINFO) << "CAEN busy, returned: " << ret << ", wait "
                        << sleep_time << "ms and try again..";
        std::this_thread::sleep_for(std::chrono::milliseconds(sleep_time));
        if (!ping()) return 0;
        ret =
            CAENHV_GetChParam(handle, idx_slot, "VMon", 1, &channel_, &result);
    }
    return result;
}
