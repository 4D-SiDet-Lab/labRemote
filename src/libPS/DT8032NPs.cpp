#include "DT8032NPs.h"

#include <algorithm>
#include <thread>

#include "Logger.h"
#include "TextSerialCom.h"

// Register power supply
#include "PowerSupplyRegistry.h"
REGISTER_POWERSUPPLY(DT8032NPs)

DT8032NPs::DT8032NPs(const std::string& name)
    : DT803xPs(name, {"DT8032"}, Polarity::Negative, false, 105e-6, 8) {}
