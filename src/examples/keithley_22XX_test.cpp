#include <iostream> //inputs and outputs
#include <stdlib.h> //atoi and atof
#include "Logger.h"
#include "Keithley22XX.h"

loglevel_e loglevel = logDEBUG;

int main(int argc, char*argv[]) {

  if(argc > 2){ 
    std::cout << "Device name: " << argv[1] << std::endl; //First argument is USB device name
    std::cout << "Baud rate: " << argv[2] << std::endl; //Baud rate
    Keithley22XX meter(argv[1], 23);
    meter.init();
    if(argc < 4) {
        meter.turnOff();
        std::cout << "Not enough parameters to operate, PS was turned off" << std::endl;
        std::cout << "To switch on channel 1 and operate up to a maximum voltage and current, provide <VOLTAGE> <CURRENT> <1/0>" << std::endl;
	return 0;
    }
    std::cout << "Voltage set at: " << argv[3] << "V" << std::endl; //Required voltage, sent to Keithley in init function
    double volt;
    double cur;
    volt = atof(argv[3]); //Convert string to float for later
    cur = atof(argv[4]);
    int power_on;
    power_on =atoi(argv[5]); //Convert power string to int for later
    
    if(power_on){ //If power!=0, turn on and initiate
      meter.turnOn();
      std::cout << "Keithley is turning on..." << std::endl;
      meter.setVoltage(volt);
      meter.setCurrent(cur);
    }
    else{ //If power=0 turn off
      meter.turnOff();
      std::cout << "Keithley is turning off..." << std::endl;
    }
  }
  else{ //error message if wrong no of arguments used
    std::cout << "The wrong number of arguments have been input. Please input in the following order: dev/USB, Baud rate, required voltage (V), required current and 0/1 for on/off" << std::endl;
    return -1;
  }

//  meter.setSource(KeithleyMode::CURRENT, 1e-3, 1e-3);
//  meter.setSense(KeithleyMode::VOLTAGE, 10, 10);

  //meter.turnOn();

//Keithley22XX meter(argv[1], 23);

  //for (unsigned i=0; i<10; i++) {
    //logger(logINFO) << meter.getCurrent();
    //sleep(1);
  //}

  //meter.turnOff();

  return 0;
}

