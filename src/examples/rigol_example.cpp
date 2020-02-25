#include <unistd.h>
#include <stdlib.h>
#include <getopt.h>
#include <iostream>
#include <string>
#include <vector>
#include <algorithm>
#include <memory>

#include "Logger.h"
#include "RigolDP832.h"
#include "EquipConf.h"
#include "IPowerSupply.h"

#include <nlohmann/json.hpp>
using json = nlohmann::json;


//------ SETTINGS
loglevel_e loglevel = logINFO;
std::string port("/dev/usbtmc0");
int channel = 1;
std::string configFile;
//---------------


void usage(char *argv[]) {
  std::cerr << "Usage: " << argv[0] << " [options] command [parameters]" << std::endl;
  std::cerr << "List of possible COMMAND:" << std::endl;
  std::cerr << "  get-current    Get reading of current [A]" << std::endl;
  std::cerr << "  get-voltage    Get reading of voltage [V]" << std::endl;
  std::cerr << "  power-on [V I]   Power ON PS, optionally setting voltage to V in Volts and current to I in Ampere." << std::endl;
  std::cerr << "  power-off      Power OFF PS" << std::endl;
  std::cerr << "" << std::endl;
  std::cerr << "List of options:" << std::endl;
  std::cerr << " -c, --channel Ch  Set PS channel to work on to Ch (default: " << channel << ")" << std::endl;
  std::cerr << " -p, --port        Set serial port to which the PS is connected to (default: " << port << ")" << std::endl;
  std::cerr << " --debug           Enable more verbose printout"  << std::endl;
  std::cerr << "" << std::endl;
  std::cerr << "" << std::endl;
}

int main(int argc, char*argv[]) {

  if (argc < 1) {
    usage(argv);
    return 1;
  }

  //Parse command-line
  int c;
  const int DEBUG_OPTION = 1000;
  while (1) {
    int option_index = 0;
    static struct option long_options[] = {
      {"channel",  required_argument, 0,  'c' },
      {"port",     required_argument, 0,  'p' },
      {"config",   required_argument, 0,  'f' },
      {"debug",    required_argument, 0,  DEBUG_OPTION },
      {0,          0,                 0,  0 }
    };
    
    c = getopt_long(argc, argv, "c:p:f:", long_options, &option_index);
    if (c == -1)
      break;

    switch (c) {
    case 'c':
      channel = atoi(optarg);
      break;
    case 'p':
      port = optarg;
      break;
    case 'f':
      configFile = optarg;
      break;
    case DEBUG_OPTION:
      loglevel = logDEBUG;
      break;
    default:
      std::cerr << "Invalid option supplied. Aborting." << std::endl;
      std::cerr << std::endl;
      usage(argv);
    }
  }

  std::string command;
  std::vector<std::string> params;
  if (optind < argc) {
    command = argv[optind++];
    std::transform(command.begin(), command.end(), command.begin(), ::tolower);
    while (optind < argc) {
      std::string p(argv[optind++]);
      std::transform(p.begin(), p.end(), p.begin(), ::tolower);
      params.push_back(p);
    }
  } else {
    std::cerr << "Required command argument missing." << std::endl;
    std::cerr << std::endl;
    usage(argv);
    return 1;
  }

  //check if config file is provided, if not create JSON config
  EquipConf hw;
  if (configFile.empty()) {
    json jconfig = R"(
      {
         "version": "1.0",
       
         "options" : {
            "autoconfigure": false
         },

         "hardware": {
            "PS" : {
               "hw-type": "PS",
               "hw-model": "RigolDP832",
               "communication": {
                  "protocol" : "usb",
                  "port" : "/dev/usbtmc0"
               }
            }
         }  
      }
    )"_json;
    jconfig["hardware"]["PS"]["communication"]["port"] = port;
    hw.setHardwareConfig(jconfig);
  } else {
    hw.setHardwareConfig(configFile);
  }

  if (loglevel >= logDEBUG) std::cout << "Configuring power-supply." << std::endl;
  std::shared_ptr<IPowerSupply> PS = hw.getPowerSupply("PS");
  json psConfig = PS->getConfiguration();
  
  if (loglevel >= logDEBUG) {
    std::cout << "Settings: " << std::endl;
    std::cout << " USB port: " << psConfig["communication"]["port"] << std::endl;
    std::cout << " PS channel: " << channel << std::endl;    
  }
  
  //Initialize PS communication
  if (loglevel >= logDEBUG) std::cout << "Connecting power-supply." << std::endl;  
  PS->connect();
  if (loglevel >= logDEBUG) std::cout << "Initializing power-supply." << std::endl;    
  PS->initialize();

  //Now interpret command
  if (loglevel >= logDEBUG) std::cout << "Sending commend to power-supply." << std::endl;      
  if (command == "get-current") {
    if (loglevel >= logDEBUG) std::cout << "Current: ";
    std::cout << PS->getCurrentStr(channel);
    if (loglevel >= logDEBUG) std::cout << " A";
    std::cout << std::endl;
  } else if (command == "get-voltage") {
    if (loglevel >= logDEBUG) std::cout << "Voltage: ";    
    std::cout << PS->getVoltageStr(channel);
    if (loglevel >= logDEBUG) std::cout << " V";
    std::cout << std::endl;
  } else if (command == "power-off") {
    if (loglevel >= logDEBUG) std::cout << "Powering OFF." << std::endl;
    PS->turnOff(channel);
  } else if (command == "power-on") {    
    if (loglevel >= logDEBUG) std::cout << "Powering ON." << std::endl;
    std::shared_ptr<RigolDP832> PSRigol = std::dynamic_pointer_cast<RigolDP832>(PS);
    PSRigol->initialize();
    if (params.size() > 0) {
      if (params.size() != 2) {
        std::cerr << "Invalid number of parameters to power-on command." << std::endl;
        std::cerr << std::endl;
        usage(argv);
        return 1;
      }
      PSRigol->setVoltageCurrent(channel, atof(params[0].c_str()), atof(params[1].c_str()));
    }
    PSRigol->turnOn(channel);
  }

  if (loglevel >= logDEBUG) std::cout << "All done." << std::endl;        
  return 0;
}
