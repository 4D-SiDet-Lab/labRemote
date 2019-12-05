#include "LinearCalibration.h"

#include <cmath>

LinearCalibration::LinearCalibration(uint32_t max, double reference_max, double reference_min)
  : m_reference_max(reference_max), m_reference_min(reference_min), m_max(max)
{ }

LinearCalibration::~LinearCalibration()
{ }

double LinearCalibration::calibrate(int32_t counts)
{ return (double)counts/m_max*(m_reference_max-m_reference_min); }

int32_t LinearCalibration::uncalibrate(double value)
{ return round(value*m_max/(m_reference_max-m_reference_min)); }
