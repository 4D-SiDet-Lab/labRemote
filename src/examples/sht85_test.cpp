#include <iostream>
#include <memory>
#include <iomanip>
#include <unistd.h>
#include <math.h>

#include "I2CFTDICom.h"
#include "Logger.h"
#include "SHT85.h"

#include "I2CDevComuino.h"
#include "I2CDevCom.h"

int main(int argc, char*argv[])
{
#ifdef FTDI
  std::shared_ptr<I2CCom> i2c=std::make_shared<I2CFTDICom>(0x44);
  std::shared_ptr<ClimateSensor> sensor=std::make_shared<SHT85>(i2c);

  for(uint32_t i=0;i<10000;i++)
    {
      sensor->read();
      std::cout << sensor->temperature() << "\t" << sensor->humidity() << std::endl;
    }
#else
  std::shared_ptr<TextSerialCom> TC(new TextSerialCom("/dev/ttyACM0", B9600));
  TC->setTermination("\r\n");
  TC->init();
  std::shared_ptr<I2CCom> i2c(new I2CDevComuino(0x44, TC));

  std::shared_ptr<ClimateSensor> sensor=std::make_shared<SHT85>(i2c);
  
  for(uint32_t i=0;i<10000;i++){
    sensor->read();
    std::cout << sensor->temperature() << "\t" << sensor->humidity() << std::endl;
  }
  
return 0;
#endif

  return 0;
}

