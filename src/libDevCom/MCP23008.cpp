#include "MCP23008.h"

MCP23008::MCP23008(std::shared_ptr<I2CCom> com)
  : IOExpander(), m_com(com)
{
  m_com->write_reg8(MCP23008_IPOL, 0x0); // Do not support inversion
}

void MCP23008::setIO(uint32_t bit, bool output)
{
  uint8_t value=m_com->read_reg8(MCP23008_IODIR);
  if(output)
    value|= (1<<bit);
  else
    value&=~(1<<bit);
  setIO(value);
}

void MCP23008::write(uint32_t bit, bool value)
{
  uint8_t oldvalue=read();
  if(value)
    oldvalue|= (1<<bit);
  else
    oldvalue&=~(1<<bit);
  write(oldvalue);
}

bool MCP23008::read(uint32_t bit)
{
  uint8_t value=read();
  return (value>>bit)&1;
}
  
void MCP23008::setIO(uint32_t output)
{
  m_com->write_reg8(MCP23008_IODIR, output);
}

void MCP23008::write(uint32_t value)
{
  m_com->write_reg8(MCP23008_GPIO, value);
}

uint32_t MCP23008::read()
{ 
  m_com->write_reg8(MCP23008_OLAT);
  return m_com->read_reg8()&0xFF;
}

