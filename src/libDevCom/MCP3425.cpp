#include "MCP3425.h"

#include "LinearCalibration.h"

#include "NotSupportedException.h"
#include "OutOfRangeException.h"

MCP3425::MCP3425(std::shared_ptr<I2CCom> com)
  : ADCDevice(std::make_shared<LinearCalibration>(2.048, 0x7FFF)),
    m_com(com)
{
  m_com->write_reg8(0x18);
}

uint32_t MCP3425::readCount()
{
  uint16_t value=m_com->read_reg16();
  return value&0x7FFF;
}

uint32_t MCP3425::readCount(uint8_t ch)
{
  if(ch!=0) throw OutOfRangeException(ch,0,0);
  return readCount();
}

void MCP3425::readCount(const std::vector<uint8_t>& chs, std::vector<uint32_t>& counts)
{
  for(uint8_t ch : chs)
    {
      if(ch!=0) throw OutOfRangeException(ch,0,0);
      counts.push_back(readCount());
    }
}
