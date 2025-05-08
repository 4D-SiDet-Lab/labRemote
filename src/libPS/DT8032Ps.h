#ifndef DT8032PS_H
#define DT8032PS_H

#include "DT803xPs.h"

//! \brief Implementation for the CAEN DT5472N power supplies
/**
 * [Reference](https://www.caen.it/products/dt5472/)
 *
 * Note: This is the negative output voltage variation.
 */
class DT8032Ps : public DT803xPs {
 public:
    DT8032Ps(const std::string& name);
    ~DT8032Ps() = default;
};

#endif  // DT8032PS_H
