#include "ICom.h"
#include <iostream>
ICom::ICom() {}

bool ICom::is_open() { return m_good; }

void ICom::setInterlock(std::string file) { m_interlock = file; }