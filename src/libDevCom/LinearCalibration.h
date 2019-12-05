#ifndef LINEARCALIBRATION_H
#define LINEARCALIBRATION_H

#include "DeviceCalibration.h"

class LinearCalibration : public DeviceCalibration
{
public:
  LinearCalibration(uint32_t max, double reference_max, double reference_min = 0);
  virtual ~LinearCalibration();

  virtual double calibrate(int32_t counts);
  virtual int32_t uncalibrate(double value);

private:
  double m_reference_max;
  double m_reference_min;
  uint32_t m_max;
};

#endif // LINEARCALIBRATION_H
