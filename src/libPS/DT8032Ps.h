#ifndef DT8032PS_H
#define DT8032PS_H

#include "DT803xPs.h"

//! \brief Base implementation for the CAEN DT8033NPs power supplies
/**
 *
 * [Programming Manual](https://www.caen.it/products/dt8032/)
 */
class DT8032Ps : public DT803xPs {
 public:
    DT8032Ps(const std::string& name);
    ~DT8032Ps() = default;
};

#endif  // DT8032PS_H
