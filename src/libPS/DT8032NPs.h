#ifndef DT8032NPS_H
#define DT8032NPS_H

#include "DT803xPs.h"

//! \brief Implementation for the CAEN DT5472N power supplies
/**
 * [Reference](https://www.caen.it/products/dt8032/)
 *
 * Note: This is the negative output voltage variation.
 */
class DT8032NPs : public DT803xPs {
 public:
    DT8032NPs(const std::string& name);
    ~DT8032NPs() = default;
};

#endif  // DT8032NPS_H
