#include "CAENSY5527dev.h"

#include <stdio.h>
#include <stdlib.h>

#include <algorithm>
#include <cmath>
#include <stdexcept>
#include <thread>

#include "Logger.h"
#include "time.h"

#ifndef UNIX
#define UNIX
#endif

#include "CAENHVWrapper.h"

CAENSY5527dev::CAENSY5527dev() {}

void CAENSY5527dev::setConfiguration(std::string ip_address_,
                                     std::string username_,
                                     std::string password_) {
    ip_address = ip_address_;
    username = username_;
    password = password_;

    srand(time(NULL));

    init();
}

bool CAENSY5527dev::ping() {
    logger(logINFO) << "Clear alarm... ";
    clearAlarm();
    return true;  // do nothing
}

bool CAENSY5527dev::init() {
    auto start = std::chrono::high_resolution_clock::now();
    int ret = CAENHV_InitSystem(
        SY5527, LINKTYPE_TCPIP, (char *)ip_address.c_str(),
        (char *)username.c_str(), (char *)password.c_str(), &handle);

    while (CAENHV_OK != ret) {
        auto finish_this = std::chrono::high_resolution_clock::now();
        std::chrono::duration<double> elapsed_this = finish_this - start;
        if (elapsed_this.count() > 30) {
            logger(logINFO) << "WARNING! Spent more than 30 seconds in init(). "
                               "Give up now.";
            return false;  // more than 30 seconds trying, give up
        }

        int sleep_time = 200 + rand() % 500;
        logger(logDEBUG) << "WARNING! CAENHV_InitSystem return: " << ret
                         << ", wait " << sleep_time << "ms and init again..";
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

void CAENSY5527dev::log_out() {
    int ret = CAENHV_DeinitSystem(handle);
    if (CAENHV_OK != ret)
        logger(logDEBUG) << "WARNING! CAENHV_DeinitSystem return: " << ret
                         << ", error: " << CAENHV_GetError(handle);
    std::this_thread::sleep_for(std::chrono::milliseconds(20));
    handle = -1;
}

void CAENSY5527dev::reset() {
    // do nothing
}

void CAENSY5527dev::clearAlarm() { CAENHV_ExecComm(handle, "ClearAlarm"); }

void CAENSY5527dev::setSlot(unsigned short idx_, bool isHV_) {
    idx_slot = idx_;
    isHV = isHV_;
}

std::vector<unsigned short> CAENSY5527dev::getSerNumList() {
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

    std::vector<unsigned short> SerNumList_return;
    for (int idx = 0; idx < NrOfSlot; idx++) {
        SerNumList_return.push_back(SerNumList[idx]);
    }

    logger(logDEBUG) << "NrOfSlot: " << NrOfSlot;
    logger(logDEBUG) << "NrOfChList: ";
    for (int idx = 0; idx < NrOfSlot; idx++)
        logger(logDEBUG) << NrOfChList[idx] << " ";
    logger(logDEBUG) << "ModelList: " << ModelList;
    logger(logDEBUG) << "DescriptionList: " << DescriptionList;
    logger(logDEBUG) << "SerNumList: ";
    for (int idx = 0; idx < NrOfSlot; idx++)
        logger(logDEBUG) << SerNumList[idx] << " ";

    return SerNumList_return;
}

void CAENSY5527dev::turnOn(unsigned channel) {
    unsigned long On = 1;
    unsigned short channel_ = channel;
    int ret = CAENHV_SetChParam(handle, idx_slot, "Pw", 1, &channel_, &On);
    while (CAENHV_OK != ret) {
        int sleep_time = 1 + rand() % 10;
        logger(logINFO) << "CAEN busy, returned: " << ret << ", wait "
                        << sleep_time << "ms and try again..";
        std::this_thread::sleep_for(std::chrono::milliseconds(sleep_time));
        if (!init()) return;
        ret = CAENHV_SetChParam(handle, idx_slot, "Pw", 1, &channel_, &On);
    }
}

void CAENSY5527dev::turnOff(unsigned channel) {
    unsigned long On = 0;
    unsigned short channel_ = channel;
    int ret = CAENHV_SetChParam(handle, idx_slot, "Pw", 1, &channel_, &On);
    while (CAENHV_OK != ret) {
        int sleep_time = 1 + rand() % 10;
        logger(logINFO) << "CAEN busy, returned: " << ret << ", wait "
                        << sleep_time << "ms and try again..";
        std::this_thread::sleep_for(std::chrono::milliseconds(sleep_time));
        if (!init()) return;
        ret = CAENHV_SetChParam(handle, idx_slot, "Pw", 1, &channel_, &On);
    }
}

bool CAENSY5527dev::isOn(unsigned channel) {
    unsigned long On = 1;
    unsigned short channel_ = channel;
    int ret = CAENHV_GetChParam(handle, idx_slot, "Pw", 1, &channel_, &On);
    while (CAENHV_OK != ret) {
        int sleep_time = 1 + rand() % 10;
        logger(logINFO) << "CAEN busy, returned: " << ret << ", wait "
                        << sleep_time << "ms and try again..";
        std::this_thread::sleep_for(std::chrono::milliseconds(sleep_time));
        if (!init()) return true;
        ret = CAENHV_GetChParam(handle, idx_slot, "Pw", 1, &channel_, &On);
    }
    return On == 1;
}

std::string CAENSY5527dev::identify() {
    char temp[100];
    int ret = CAENHV_GetSysProp(handle, "ModelName", temp);
    while (CAENHV_OK != ret) {
        int sleep_time = 1 + rand() % 10;
        logger(logINFO) << "CAEN busy, returned: " << ret << ", wait "
                        << sleep_time << "ms and try again..";
        std::this_thread::sleep_for(std::chrono::milliseconds(sleep_time));
        if (!init()) return "";
        ret = CAENHV_GetSysProp(handle, "ModelName", temp);
    }

    return temp;
}

void CAENSY5527dev::setCurrentLevel(double cur, unsigned channel) {
    unsigned short channel_ = channel;
    float cur_ = isHV ? 1000000.0 * cur : cur;  // in unit of A
    int ret = CAENHV_SetChParam(handle, idx_slot, "I0Set", 1, &channel_, &cur_);
    while (CAENHV_OK != ret) {
        int sleep_time = 1 + rand() % 10;
        logger(logINFO) << "CAEN busy, returned: " << ret << ", wait "
                        << sleep_time << "ms and try again..";
        std::this_thread::sleep_for(std::chrono::milliseconds(sleep_time));
        if (!init()) return;
        ret = CAENHV_SetChParam(handle, idx_slot, "I0Set", 1, &channel_, &cur_);
    }
}

double CAENSY5527dev::getCurrentLevel(unsigned channel) {
    float result = 0;
    unsigned short channel_ = channel;
    int ret =
        CAENHV_GetChParam(handle, idx_slot, "I0Set", 1, &channel_, &result);
    while (CAENHV_OK != ret) {
        int sleep_time = 1 + rand() % 10;
        logger(logINFO) << "CAEN busy, returned: " << ret << ", wait "
                        << sleep_time << "ms and try again..";
        std::this_thread::sleep_for(std::chrono::milliseconds(sleep_time));
        if (!init()) return 0;
        ret =
            CAENHV_GetChParam(handle, idx_slot, "I0Set", 1, &channel_, &result);
    }
    return isHV ? result / 1000000.0 : result;  // in unit of A
}

void CAENSY5527dev::setCurrentProtect(double maxcur, unsigned channel) {
    setCurrentLevel(maxcur, channel);
}

double CAENSY5527dev::getCurrentProtect(unsigned channel) {
    return getCurrentLevel(channel);
}

double CAENSY5527dev::measureCurrent(unsigned channel) {
    float result = 0;
    unsigned short channel_ = channel;
    int ret =
        CAENHV_GetChParam(handle, idx_slot, "IMon", 1, &channel_, &result);
    while (CAENHV_OK != ret) {
        int sleep_time = 1 + rand() % 10;
        logger(logINFO) << "CAEN busy, returned: " << ret << ", wait "
                        << sleep_time << "ms and try again..";
        std::this_thread::sleep_for(std::chrono::milliseconds(sleep_time));
        if (!init()) return 0;
        ret =
            CAENHV_GetChParam(handle, idx_slot, "IMon", 1, &channel_, &result);
    }
    return isHV ? result / 1000000.0 : result;
}

void CAENSY5527dev::setVoltageLevel(double volt, unsigned channel) {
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
        if (!init()) return;
        ret =
            CAENHV_SetChParam(handle, idx_slot, "V0Set", 1, &channel_, &volt_);
    }
}

double CAENSY5527dev::getVoltageLevel(unsigned channel) {
    float result = 0;
    unsigned short channel_ = channel;
    int ret =
        CAENHV_GetChParam(handle, idx_slot, "V0Set", 1, &channel_, &result);
    while (CAENHV_OK != ret) {
        int sleep_time = 1 + rand() % 10;
        logger(logINFO) << "CAEN busy, returned: " << ret << ", wait "
                        << sleep_time << "ms and try again..";
        std::this_thread::sleep_for(std::chrono::milliseconds(sleep_time));
        if (!init()) return 0;
        ret =
            CAENHV_GetChParam(handle, idx_slot, "V0Set", 1, &channel_, &result);
    }
    return result;
}

void CAENSY5527dev::setVoltageProtect(double maxvolt, unsigned channel) {
    unsigned short channel_ = channel;
    float maxvolt_ = std::fabs(maxvolt);
    int ret =
        CAENHV_SetChParam(handle, idx_slot, "OVVThr", 1, &channel_, &maxvolt_);
    while (CAENHV_OK != ret) {
        int sleep_time = 1 + rand() % 10;
        logger(logINFO) << "CAEN busy, returned: " << ret << ", wait "
                        << sleep_time << "ms and try again..";
        std::this_thread::sleep_for(std::chrono::milliseconds(sleep_time));
        if (!init()) return;
        ret = CAENHV_SetChParam(handle, idx_slot, "OVVThr", 1, &channel_,
                                &maxvolt_);
    }
}

double CAENSY5527dev::getVoltageProtect(unsigned channel) {
    float result = 0;
    unsigned short channel_ = channel;
    int ret =
        CAENHV_GetChParam(handle, idx_slot, "OVVThr", 1, &channel_, &result);
    while (CAENHV_OK != ret) {
        int sleep_time = 1 + rand() % 10;
        logger(logINFO) << "CAEN busy, returned: " << ret << ", wait "
                        << sleep_time << "ms and try again..";
        std::this_thread::sleep_for(std::chrono::milliseconds(sleep_time));
        if (!init()) return 0;
        ret = CAENHV_GetChParam(handle, idx_slot, "OVVThr", 1, &channel_,
                                &result);
    }
    return result;
}

void CAENSY5527dev::setVoltageUnder(double minvolt, unsigned channel) {
    unsigned short channel_ = channel;
    float minvolt_ = minvolt;
    int ret =
        CAENHV_SetChParam(handle, idx_slot, "UNVThr", 1, &channel_, &minvolt_);
    while (CAENHV_OK != ret) {
        int sleep_time = 1 + rand() % 10;
        logger(logINFO) << "CAEN busy, returned: " << ret << ", wait "
                        << sleep_time << "ms and try again..";
        std::this_thread::sleep_for(std::chrono::milliseconds(sleep_time));
        if (!init()) return;
        ret = CAENHV_SetChParam(handle, idx_slot, "UNVThr", 1, &channel_,
                                &minvolt_);
    }
}

double CAENSY5527dev::getVoltageUnder(unsigned channel) {
    float result = 0;
    unsigned short channel_ = channel;
    int ret =
        CAENHV_GetChParam(handle, idx_slot, "UNVThr", 1, &channel_, &result);
    while (CAENHV_OK != ret) {
        int sleep_time = 1 + rand() % 10;
        logger(logINFO) << "CAEN busy, returned: " << ret << ", wait "
                        << sleep_time << "ms and try again..";
        std::this_thread::sleep_for(std::chrono::milliseconds(sleep_time));
        if (!init()) return 0;
        ret = CAENHV_GetChParam(handle, idx_slot, "UNVThr", 1, &channel_,
                                &result);
    }
    return result;
}

double CAENSY5527dev::measureVoltage(unsigned channel) {
    float result = 0;
    unsigned short channel_ = channel;
    int ret =
        CAENHV_GetChParam(handle, idx_slot, "VMon", 1, &channel_, &result);
    while (CAENHV_OK != ret) {
        int sleep_time = 1 + rand() % 10;
        logger(logINFO) << "CAEN busy, returned: " << ret << ", wait "
                        << sleep_time << "ms and try again..";
        std::this_thread::sleep_for(std::chrono::milliseconds(sleep_time));
        if (!init()) return 0;
        ret =
            CAENHV_GetChParam(handle, idx_slot, "VMon", 1, &channel_, &result);
    }
    return result;
}
