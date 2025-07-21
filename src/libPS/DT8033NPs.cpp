#include "DT8033NPs.h"

#include <algorithm>
#include <thread>

#include "Logger.h"
#include "ScopeLock.h"
#include "TextSerialCom.h"

// Register power supply
#include "PowerSupplyRegistry.h"
REGISTER_POWERSUPPLY(DT8033NPs)

DT8033NPs::DT8033NPs(const std::string& name)
    : DT803xPs(name, {"DT8033"}, Polarity::Negative, false, 105e-6, 8) {}
