//std/stl
#include <iostream>
#include <memory> // shared_ptr, unique_ptr
#include <stdint.h>

//labremote
#include "AD799X.h"
#ifdef FTDI
#include "FT232H.h"
#include "I2CFTDICom.h"
#endif

int main(int argc, char* argv[])
{
#ifndef FTDI_ENABLED
    std::cerr << "FTDI support is not enabled." << std::endl;
    return 1;
#else

    // this is our I2C bus primary -- on the FT232H device -- that will control communication
    // with our I2C secondaries (the ADCs)
    std::shared_ptr<FT232H> ft232;
    try
    {
        ft232 = std::make_shared<FT232H>(MPSSEChip::Protocol::I2C
                                        ,MPSSEChip::Speed::FOUR_HUNDRED_KHZ
                                        ,MPSSEChip::Endianness::MSBFirst);
        std::cout << "Iniialized MPSSE: " << ft232->to_string() << std::endl;
    }
    catch(std::exception& e)
    {
        std::cout << "Failed to initialize MPSSE: " << e.what() << std::endl;
        return 1;
    }

    // setup control of I2C secondary: ADC0 at bus address 0x21
    std::shared_ptr<I2CFTDICom> com0(new I2CFTDICom(ft232, 0x21));
    std::unique_ptr<AD799X> adc0(new AD799X(2.5, AD799X::Model::AD7998, com0));

    // setup control of I2C secondary: ADC1 at bus address 0x22
    std::shared_ptr<I2CFTDICom> com1(new I2CFTDICom(ft232, 0x22));
    std::unique_ptr<AD799X> adc1(new AD799X(2.5, AD799X::Model::AD7998, com1));

    uint8_t vddd_chan = 0; // Channel 0 on ADC0 samples VDDD
    uint8_t ntc_chan = 6; // Channel 6 on ADC1 amples the NTC

    std::cout << "------------------" << std::endl;
    for(size_t i = 0; i < 10; i++)
    {
        std::cout << "[" << i << "] VDD = " << adc0->read(vddd_chan) << ", NTC = " << adc1->read(ntc_chan) <<  std::endl;
    }
    std::cout << "------------------" << std::endl;

    return 0;
#endif // FTDI
}
