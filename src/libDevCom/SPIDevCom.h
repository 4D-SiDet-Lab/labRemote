#ifndef SPIDEVCOM_H
#define SPIDEVCOM_H

#include "SPICom.h"

/** SPI communicatoin via spidev driver
 *
 * Implements communication with SPI devices using the user-space
 * Linux [spidev](https://www.kernel.org/doc/Documentation/spi/spidev)
 * driver.
 */
class SPIDevCom : public SPICom {
 public:
    /**
     * \param spidev Path to device file for the corresponding SPI device/
     */
    SPIDevCom(const std::string& spidev);
    virtual ~SPIDevCom();

    //
    // Write commands
    virtual void write_reg32(uint32_t address, uint32_t data);
    virtual void write_reg16(uint32_t address, uint16_t data);
    virtual void write_reg8(uint32_t address, uint8_t data);

    virtual void write_reg32(uint32_t data);
    virtual void write_reg16(uint16_t data);
    virtual void write_reg8(uint8_t data);

    virtual void write_block(uint32_t address,
                             const std::vector<uint8_t>& data);
    virtual void write_block(const std::vector<uint8_t>& data);

    //
    // Read commands
    virtual uint32_t read_reg32(uint32_t address);
    virtual uint32_t read_reg24(uint32_t address);
    virtual uint16_t read_reg16(uint32_t address);
    virtual uint8_t read_reg8(uint32_t address);

    virtual uint32_t read_reg32();
    virtual uint32_t read_reg24();
    virtual uint16_t read_reg16();
    virtual uint8_t read_reg8();

    virtual void read_block(uint32_t address, std::vector<uint8_t>& data);
    virtual void read_block(std::vector<uint8_t>& data);

    /** Request exclusive access to device.
     *
     * If a single hardware bus is used to connect multiple devices,
     * the access to all of them should be locked to remove changes
     * of cross-talk.
     *
     * Throw `std::runtime_error` on error.
     */
    virtual void lock();

    /** Release exclusive access to device.
     *
     * Throw `std::runtime_error` on error.
     */
    virtual void unlock();

 private:
    //! File handle for communication
    int m_fh = 0;

    //! Count number of lock() calls on this device
    uint32_t m_lock_counter = 0;
};

#endif  // SPIDEVCOM_H
