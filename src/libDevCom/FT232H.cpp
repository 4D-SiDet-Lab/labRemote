#include "FT232H.h"

//labremote
#include "Logger.h"

FT232H::FT232H(MPSSEChip::Protocol protocol, MPSSEChip::Speed speed, MPSSEChip::Endianness endianness,
            int vendor_id, int product_id) :
    MPSSEChip(protocol, speed, endianness, vendor_id, product_id)
{}
