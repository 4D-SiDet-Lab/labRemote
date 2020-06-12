#ifndef I2CDEVCOMUINO_H
#define I2CDEVCOMUINO_H

#include "I2CCom.h"

#include "TextSerialCom.h"
#include <memory>

class I2CDevComuino : public I2CCom
{
public:
  I2CDevComuino(uint8_t deviceAddr, std::shared_ptr<TextSerialCom> serial);
  virtual ~I2CDevComuino() =default;

  //
  // Write commands
  virtual void write_reg32(uint32_t address, uint32_t data);
  virtual void write_reg16(uint32_t address, uint16_t data);
  virtual void write_reg8 (uint32_t address, uint8_t  data);

  virtual void write_reg32(uint32_t data);
  virtual void write_reg16(uint16_t data);
  virtual void write_reg8 (uint8_t  data);

  virtual void write_block(uint32_t address, const std::vector<uint8_t>& data);
  virtual void write_block(const std::vector<uint8_t>& data);

  //
  // Read commands
  virtual uint32_t read_reg32(uint32_t address);
  virtual uint32_t read_reg24(uint32_t address);
  virtual uint16_t read_reg16(uint32_t address);
  virtual uint8_t  read_reg8 (uint32_t address);

  virtual uint32_t read_reg32();
  virtual uint32_t read_reg24();
  virtual uint16_t read_reg16();
  virtual uint8_t  read_reg8 ();

  virtual void read_block(uint32_t address, std::vector<uint8_t>& data);
  virtual void read_block(std::vector<uint8_t>& data);
    
private:
  std::shared_ptr<TextSerialCom> m_serial;
};

#endif // I2CDEVCOMUINO_H
