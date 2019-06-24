#include <iostream>

#include "Logger.h"
#include "Keithley22XX.h"

loglevel_e loglevel = logDEBUG;

int main(int argc, char*argv[]) {

  if(argc > 1){ 
    std::cout << argv[1] << std::endl;
  }else{
    std::cout << "This program expects a cmd argv[1]. Now it will (NOT) crash..." << std::endl;
    return -1;
  }
  Keithley22XX meter(argv[1], 23);
  meter.init();

//  meter.setSource(KeithleyMode::CURRENT, 1e-3, 1e-3);
//  meter.setSense(KeithleyMode::VOLTAGE, 10, 10);

  meter.turnOn();

  for (unsigned i=0; i<10; i++) {
    logger(logINFO) << meter.getCurrent();
    sleep(1);
  }

  meter.turnOff();

  return 0;
}

