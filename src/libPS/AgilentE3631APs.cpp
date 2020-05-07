#include "AgilentE3631APs.h"

//Register power supply
#include "PowerSupplyRegistry.h"
REGISTER_POWERSUPPLY(AgilentE3631APs)

AgilentE3631APs::AgilentE3631APs(const std::string& name) :
AgilentPs(name, {"E3631A"}, 3)
{ }
