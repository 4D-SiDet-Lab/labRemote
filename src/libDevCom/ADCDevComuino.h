#ifndef ADCDEVCOMUINO
#define ADCDEVCOMUINO

#include <stdint.h>

#include <memory>
#include <vector>
#include <string>
#include <sstream>

#include "TextSerialCom.h"
#include "ADCDevice.h"

class ADCDevComuino : public ADCDevice
{
public:
  ADCDevComuino(double reference, std::shared_ptr<TextSerialCom> com);
  virtual ~ADCDevComuino();

  virtual int32_t readCount();
  virtual int32_t readCount(uint8_t ch);
  virtual void readCount(const:std:vector<uint8_t>& chs, std::vector<int32_t>& data);

private:
  std::shared_ptr<TextSerialCom> m_com;
};

#endif // ADCDEVCOMUINO_H
