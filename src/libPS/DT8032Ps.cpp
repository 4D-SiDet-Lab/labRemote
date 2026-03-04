#include "DT8032Ps.h"

#include <algorithm>
#include <thread>

#include "Logger.h"
#include "TextSerialCom.h"

// Register power supply
#include "PowerSupplyRegistry.h"
REGISTER_POWERSUPPLY(DT8032Ps)

DT8032Ps::DT8032Ps(const std::string& name)
    : DT803xPs(name, {"DT8032"}, Polarity::Positive, false, 105e-6, 8) {}
