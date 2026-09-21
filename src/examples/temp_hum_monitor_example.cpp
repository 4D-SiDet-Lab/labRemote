// std
#include <getopt.h>
#include <signal.h>
#include <string.h>
#include <sys/stat.h>

#include <chrono>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <map>
#include <string>
#include <thread>

// sensor com
#include "FT232H.h"
#include "I2CFTDICom.h"
#include "Logger.h"

// sensor
// #include <HYT271.h>
#include "HTS221.h"
// #include <AD799X.h>
// #include <PCA9548ACom.h>
#include <ComIOException.h>
#include <DataSinkConf.h>
#include <I2CDevCom.h>
#include <I2CDevComuino.h>
#include <IDataSink.h>
#include <TextSerialCom.h>

uint32_t tsleep = 1000;
std::string configFile;
// int rport = 0;

bool quit = false;
void cleanup(int signum) { quit = true; }

void usage(char* argv[]) {
    // std::cout << "Usage: "<< argv[0] << " [-c config file] [-s stream name]
    // [-p serial port] [-t sleep time (ms)]"<< std::endl; std::cout << "
    // defaults: -c " << configFile << " -s " << streamName<< " -p " << rport <<
    // " -t " << tsleep << std::endl;
    std::cerr << "Usage: " << argv[0] << "configfile.json" << std::endl;
    std::cerr << "List of options:" << std::endl;
    std::cerr << " -c, --config      Enable more verbose printout, use "
                 "multiple for increased debug level"
              << std::endl;  // how to increase?
    std::cerr << " -d, --debug       Enable more verbose printout, use "
                 "multiple for increased debug level"
              << std::endl;
}

struct option long_options[] = {
    // {"port",     required_argument, 0,  'p' },
    {"debug", no_argument, 0, 'd'},
    {"help", no_argument, 0, 'h'},
    {"config", required_argument, 0, 'c'},
    // {"stream",   required_argument, 0,  's' },
    // {"tsleep",   required_argument, 0,  't' },
    {0, 0, 0, 0}};

int main(int argc, char** argv) {
    if (argc < 1) {
        usage(argv);
        return 1;
    }

    int c;
    while ((c = getopt_long(argc, argv, "dhc:", long_options, NULL)) != -1) {
        switch (c) {
            // case 's':
            //   streamName = optarg;
            //   break;
            case 'd':
                logIt::incrDebug();
                break;
            case 'h':
                usage(argv);
                return 1;
            case 'c':
                configFile = optarg;
                break;
                // case 'p':
                //   rport = atoi(optarg);
                //   break;
                // case 't':
                //   tsleep = atoi(optarg);
                //   break;
            case '?':
                std::cerr << "Invalid option '" << c << "' supplied. Aborting."
                          << std::endl;
                std::cerr << std::endl;
                usage(argv);
                return 1;
        }
    }

    // create stream
    signal(SIGINT, cleanup);
    std::string serial = "12345";
    std::string product = "FT232H";

    // Initialize I2C (for DAC comm)
    std::shared_ptr<FT232H> ft232;
    try {
        ft232 = std::make_shared<FT232H>(
            MPSSEChip::Protocol::I2C, MPSSEChip::Speed::FOUR_HUNDRED_KHZ,
            MPSSEChip::Endianness::MSBFirst, product, serial);
        logger(logINFO) << "Initialized FT232H device: " << ft232->to_string();
        std::shared_ptr<I2CCom> i2c_com(new I2CFTDICom(ft232, 0x5F));

        std::shared_ptr<HTS221> sensor;
        sensor = std::make_shared<HTS221>(i2c_com);
        // HTS221 sensor(i2c_com);

        while (!quit) {
            for (uint32_t i = 0; i < 4; i++) {
                std::cout << "Init" << std::endl;
                sensor->init();
                std::cout << "Read" << std::endl;
                sensor->read();
                std::cout << sensor->temperature() << std::endl;
                std::cout << sensor->humidity() << std::endl;
                std::this_thread::sleep_for(std::chrono::milliseconds(tsleep));
            }
        }
    } catch (std::exception& e) {
        logger(logERROR) << "Failed to initialize FT232H device: " << e.what();
        return 1;
    }
    return 0;
}
