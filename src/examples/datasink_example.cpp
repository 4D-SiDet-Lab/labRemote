#include <unistd.h>
#include <stdlib.h>
#include <getopt.h>
#include <iostream>
#include <memory>
#include <string>
#include <thread>
#include <random>

#include "Logger.h"
#include "DataSinkConf.h"
#include "IDataSink.h"

//------ SETTINGS
std::string configFile;
std::string sinkName;
//---------------


void usage(char *argv[])
{
  std::cerr << "Usage: " << argv[0] << " configfile.json sinkName" << std::endl;
  std::cerr << "" << std::endl;
  std::cerr << "List of options:" << std::endl;
  std::cerr << " -d, --debug       Enable more verbose printout, use multiple for increased debug level" << std::endl;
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
      {"debug",    no_argument      , 0,  'd' },
      {0,          0,                 0,  0 }
    };
    
    c = getopt_long(argc, argv, "d", long_options, &option_index);
    if (c == -1)
      break;

    switch (c)
      {
      case 'd':
	logIt::incrDebug();
	break;
      default:
	std::cerr << "Invalid option '" << c << "' supplied. Aborting." << std::endl;
	std::cerr << std::endl;
	usage(argv);
	return 1;
      }
  }

  if(optind>argc-2)
    {
      logger(logERROR) << "Missing positional arguments.";
      usage(argv);
      return 1;
    }

  configFile =argv[optind++];
  sinkName   =argv[optind++];

  logger(logDEBUG) << "Settings:";
  logger(logDEBUG) << " Config file: " << configFile;
  logger(logDEBUG) << " Sink name: " << sinkName;

  // Crease sink
  DataSinkConf ds;
  ds.setHardwareConfig(configFile);
  std::shared_ptr<IDataSink> sink = ds.getDataSink(sinkName);

  //
  // Measurement loop

  std::random_device rd{};
  std::mt19937 gen{rd()};

  std::normal_distribution<> d0{20,1};
  sink->setTag("location","room");
  for(uint32_t i=0;i<4;i++)
    {
      sink->startMeasurement("climate", std::chrono::system_clock::now());
      sink->setField("temperature", d0(gen));
      sink->recordPoint();
      sink->endMeasurement();
      std::this_thread::sleep_for(std::chrono::seconds(1));
    }

  sink->setTag("location","fridge");  
  std::normal_distribution<> d1{0,1};
  for(uint32_t i=0;i<4;i++)
    {
      sink->startMeasurement("climate", std::chrono::system_clock::now());
      sink->setField("temperature", d1(gen));
      sink->recordPoint();
      sink->endMeasurement();
      std::this_thread::sleep_for(std::chrono::seconds(1));
    }
  
  return 0;
}
