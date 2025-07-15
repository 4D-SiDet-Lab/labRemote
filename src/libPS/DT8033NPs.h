#ifndef DT8033NPS_H
#define DT8033NPS_H

#include "DT803xPs.h"

//! \brief Base implementation for the CAEN DT8033NPs power supplies
/**
 *
 * [Programming Manual](https://www.caen.it/products/dt8033/)
 */
class DT8033NPs : public DT803xPs {
    public:
       DT8033NPs(const std::string& name);
       ~DT8033NPs() = default;
   };

#endif  // DT8033NPS_H
