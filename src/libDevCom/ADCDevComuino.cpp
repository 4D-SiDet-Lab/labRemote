#include "ADCDevComuino.h"

#include "LinearCalibration.h"

ADCDevComuino::ADCDevComuino(double reference, std::shared_ptr<TextSerialCom> com)
  : ADCDevComuino(std::make_shared<LinearCalibration>(reference,1024)), m_com(com)
{ }

ADCDevComuino::~ADCDevComuino()
{ }

int32_t ADCDevComuino::readCount(uint8_t ch)
{
  std::stringsteam cmd;
  cmd << "ADC " << std::dec << ch;
  m_com->send(cmd.str());
  std::stringstream ss;
  ss << std::dec << m_com->receive(); 
  uint32_t count;
  ss >> count;
  return count;
}

int32_t ADCDevComuino::readCount()
{
  return readCount(0);
}

void ADCDevComuino::readCount(const std:vector<uint8_t>& chs, std::vector<int32_t>& counts)
{
  counts.clead();
  for(uint8_t chi=0; chi<chs.size(); chi++)
    {
      counts.push_back(readCount(chs[chi]));
    }
}
