#ifndef MCP3425_H
#define MCP3425_H

#include <stdint.h>

#include <memory>
#include <map>

#include "I2CCom.h"
#include "ADCDevice.h"

class MCP3425 : public ADCDevice
{
public:
  MCP3425(std::shared_ptr<I2CCom> com);
  virtual ~MCP3425() =default;

  virtual uint32_t readCount();
  virtual uint32_t readCount(uint8_t ch);
  virtual void     readCount(const std::vector<uint8_t>& chs, std::vector<uint32_t>& data);

private:  
  std::shared_ptr<I2CCom> m_com;
};

#endif // MCP3425_H
