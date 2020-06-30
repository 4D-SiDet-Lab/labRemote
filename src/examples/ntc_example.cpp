//#include "SerialCom.h"
//#include "TextSerialCom.h"
#include "NTCSensor.h"
#include "Logger.h"
#include <iostream>
#include <getopt.h>
#include <chrono>
#include <thread>
#include <sstream>
#include <iomanip>
#include <cstdint>
#include <string>

// Voltage powering the NTC
float voltage=5.0;
// The pin on the Arduino connected to the NTC
uint8_t pin=0;
// The address of the device port connected to the Arduino
std::string device="/dev/ttyACM2"; 
// Resistance of resistor in voltage divider
float Rvdiv=10000.0;
// The total voltage across the voltage divider
float V=5.0;

// Information specific to the NTC
// Part number: 103KT1608
// See https://www.datasheets360.com/pdf/6686957959228959166
// ---------------------------------------------------------
// Reference temperature in Kelvin
float refTemp=298.15;
// Resistance at reference temperature in ohms
float Rref=10000.0;
// B value for NTC in Kelvin
float Bntc=3435;

void usage(char *argv[])
{
  std::cerr << "" << std::endl;
  std::cerr << "Usage: " << argv[0] << " [options]" << std::endl;
  std::cerr << "List of options:" << std::endl; 
  std::cerr << " -p, --pin P         Set the Arduino pin number connected to the NTC (default: " << pin << ")" << std::endl;  
  std::cerr << " -r, --resistance R  Set the resistance in the voltage divider (default: " << Rvdiv << ")" << std::endl;
  std::cerr << " -a, --port ADDR   Set the address of the port connected to the Arduino (default: " << device << ")" << std::endl;  
  std::cerr << " -d, --debug         Enable more verbose printout, use multiple for increased debug level"  << std::endl;
  std::cerr << " -h, --help          List the commands and options available"  << std::endl;
  std::cerr << "" << std::endl;
}


int main(int argc, char* argv[]) 
{
  // Not fully sure why a long sleep here is needed, but
  // without it the code hangs the first time the Arduino
  // is accessed after uploading a sketch
  std::this_thread::sleep_for(std::chrono::seconds(5));
  
  //Parse command-line  
  if (argc < 1)
  {
    usage(argv);
    return 1;
   }
  
  int c;
  while (true) {
    int option_index = 0;
    static struct option long_options[] = {
      {"pin", required_argument, 0,  'p' },
      {"resistance",  required_argument, 0,  'r' },
      {"port",  required_argument, 0,  'a' },
      {"debug",    no_argument      , 0,  'd' },
      {"help",     no_argument      , 0,  'h' },
      {0,          0,                 0,  0 }
    };
                                                                                
    c = getopt_long(argc, argv, "p:r:a:dh", long_options, &option_index);
    if (c == -1)  break;
    switch (c) {
      case 'p':
        try
        {
	    pin = (uint8_t)std::stoi(optarg);
        }
        catch(const std::invalid_argument& e)
        {
	    std::cerr << "Pin must be a number. "<< optarg << "supplied. Aborting." << std::endl;
      	    std::cerr << std::endl;
            usage(argv);
	    return 1;
        }
	break;
      case 'a':
	device = optarg;
	break;
      case 'r':
	try
	{
            Rvdiv = std::stoi(optarg);
	}
	catch(const std::invalid_argument& e)
	{
	    std::cerr << "Resistance must be a number. "<< optarg << "supplied. Aborting." << std::endl;
      	    std::cerr << std::endl;
            usage(argv);
	    return 1;
        }
	break;
      case 'd':
	logIt::incrDebug();
	break;
      case 'h':
	usage(argv);
	return 1;
      default:
	std::cerr << "Invalid option '" << c << "' supplied. Aborting." << std::endl;
	std::cerr << std::endl;
	usage(argv);
	return 1;
      }
  }

  logger(logDEBUG) << "Device port: " << device;

  //TextSerialCom com(device, B9600);
  //com.setTermination("\r\n");
  //com.init();

  NTCSensor sensor(device, pin, refTemp, Rref, Bntc, Rvdiv);
  sensor.init();
 
  while (true)
    {
      // measure temperature using NTC
      //std::string cmd="ADC "; 
      //cmd.append(pin);
      //com.send(cmd);
      //std::string response = com.receive();
      
      //std::stringstream ss;
      //uint32_t out;
      //ss << std::dec << response;
      //ss >> out;
            
      //float pin_voltage=out*voltage/1024.0;
      //logger(logDEBUG) << "Voltage at pin: " << pin_voltage;

      //float Rntc=Rvdiv*(1024-out)/out;
      //logger(logDEBUG) << "NTC Resistance: " << Rntc;

      // Temperature in Celsius
      sensor.read();
      std::this_thread::sleep_for(std::chrono::seconds(1));
      float temp=sensor.temperature();
      logger(logINFO) << "Temperature: " << temp << " C";
    }

  return 0;
}
