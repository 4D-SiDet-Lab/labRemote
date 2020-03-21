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
std::string name("PS");
int channel = 1;
std::string channelName;
std::string configFile;
//---------------


void usage(char *argv[])
{
  std::cerr << "Usage: " << argv[0] << " [options] command [parameters]" << std::endl;
  std::cerr << "List of possible COMMAND:" << std::endl;
  std::cerr << "  get-current    Get reading of current [A]" << std::endl;
  std::cerr << "  get-voltage    Get reading of voltage [V]" << std::endl;
  std::cerr << "  set-voltage    Set voltage [V]" << std::endl;
  std::cerr << "  power-on [V I] Power ON PS, optionally setting voltage to V in Volts and current to I in Ampere." << std::endl;
  std::cerr << "  power-off      Power OFF PS" << std::endl;
  std::cerr << "" << std::endl;
  std::cerr << "List of options:" << std::endl;
  std::cerr << " -n, --name PS     Name of the power supply from equipment list (default: " << name << ")" << std::endl;  
  std::cerr << " -c, --channel Ch  Set PS channel (name or number when used in conjunction with --name) to control (default: " << channel << ")" << std::endl;
  std::cerr << " -e, --equip       config.json Configuration file with the power supply definition (default: " << configFile << ")" << std::endl;
  std::cerr << " -p, --port        Set serial port if using default Rigol PS (default: " << port << ")" << std::endl;
  std::cerr << " -d, --debug       Enable more verbose printout"  << std::endl;
  std::cerr << "" << std::endl;
  std::cerr << "" << std::endl;
}

int main(int argc, char*argv[])
{

  if (argc < 1)
    {
      usage(argv);
      return 1;
    }

  //Parse command-line
  int c;
  while (1) {
    int option_index = 0;
    static struct option long_options[] = {
      {"name",     required_argument, 0,  'n' },
      {"channel",  required_argument, 0,  'c' },
      {"port",     required_argument, 0,  'p' },
      {"equip",    required_argument, 0,  'e' },
      {"debug",    no_argument      , 0,  'd' },
      {0,          0,                 0,  0 }
    };
    
    c = getopt_long(argc, argv, "n:c:p:e:d", long_options, &option_index);
    if (c == -1)
      break;

    switch (c)
      {
      case 'n':
	name = optarg;
	break;
      case 'c':
	try
	  {
	    channel    = std::stoi(optarg);
	  }
	catch(const std::invalid_argument& e)
	  {
	    channelName= optarg;
	  }
	break;
      case 'p':
	port = optarg;
	break;
      case 'e':
	configFile = optarg;
	break;
      case 'd':
	loglevel = logDEBUG;
	break;
      default:
	std::cerr << "Invalid option '" << c << "' supplied. Aborting." << std::endl;
	std::cerr << std::endl;
	usage(argv);
	return 1;
      }
  }

  std::string command;
  std::vector<std::string> params;
  if (optind < argc)
    {
      command = argv[optind++];
      std::transform(command.begin(), command.end(), command.begin(), ::tolower);
      while (optind < argc)
	{
	  std::string p(argv[optind++]);
	  std::transform(p.begin(), p.end(), p.begin(), ::tolower);
	  params.push_back(p);
	}
    }
  else
    {
      std::cerr << "Required command argument missing." << std::endl;
      std::cerr << std::endl;
      usage(argv);
      return 1;
    }

  //check if config file is provided, if not create JSON config
  EquipConf hw;
  if (configFile.empty())
  {
    logger(logDEBUG)<<"No input config file, using default";
    
      json jconfig = R"(
      {
         "version": "1.0",

         "options" : {
            "autoconfigure": false
         },

         "devices": {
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
      jconfig["devices"]["PS"]["communication"]["port"] = port;
      if(name!="PS")
	jconfig["devices"][name]=jconfig["devices"]["PS"];
      hw.setHardwareConfig(jconfig);
    }
  else
    {
      hw.setHardwareConfig(configFile);
    }

  logger(logDEBUG) << "Configuring power-supply.";
  std::shared_ptr<PowerSupplyChannel> PS;
  if(channelName.empty())
    {
      std::shared_ptr<IPowerSupply> PSreal = hw.getPowerSupply(name);
      PS = std::make_shared<PowerSupplyChannel>(name+std::to_string(channel), PSreal, channel);
    }
  else
    {
      PS = hw.getPowerSupplyChannel(channelName);
    }

  logger(logDEBUG) << "Settings:";
  logger(logDEBUG) << " PS channel: " << channel;
  
  //Now interpret command
  logger(logDEBUG) << "Sending commend to power-supply.";
  if (command == "get-current")
    {
      if (loglevel >= logDEBUG) std::cout << "Current: ";
      std::cout << PS->getCurrent();
      if (loglevel >= logDEBUG) std::cout << " A";
      std::cout << std::endl;
    }
  else if (command == "get-voltage")
    {
      if (loglevel >= logDEBUG) std::cout << "Voltage: ";    
      std::cout << PS->getVoltage();
      if (loglevel >= logDEBUG) std::cout << " V";
      std::cout << std::endl;
    }
  else if (command == "power-off")
    {
      logger(logDEBUG) << "Powering OFF.";
      PS->turnOff();
    }
  else if (command == "set-voltage")
    {
      if (params.size() > 0)
	{
	  if (params.size() != 1)
	    {
	      logger(logERROR) << "Invalid number of parameters to set-voltage command.";
	      logger(logERROR) << "";
	      usage(argv);
	      return 1;
	    }
	  logger(logDEBUG) << "Set voltage to "<< params[0];
	  PS->setVoltage(std::stod(params[0]));
	}
    }
  else if (command == "power-on")
    {
      logger(logDEBUG) << "Initializing power-supply.";
      if (params.size() > 0)
	{ // set both voltage and current
	  if (params.size() != 2)
	    {
	      logger(logERROR) << "Invalid number of parameters to power-on command.";
	      logger(logERROR) << "";
	      usage(argv);
	      return 1;
	    }
	  PS->setVoltage       (std::stod(params[0]));
	  PS->setCurrentProtect(std::stod(params[1]));
	}
      logger(logDEBUG) << "Powering ON.";
      PS->turnOn();
    }
  else
    {
      usage(argv);
    }

  logger(logDEBUG) << "All done.";
  return 0;
}
