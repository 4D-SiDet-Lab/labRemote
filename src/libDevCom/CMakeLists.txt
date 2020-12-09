# Commented files are from amacv2_tester version of the library. They still need to be
# ported to labRemote.
add_library(DevCom SHARED)
target_sources(DevCom
  PRIVATE
  DeviceCom.cpp
  UIOCom.cpp

  I2CCom.cpp
  I2CDevCom.cpp
  I2CDevComuino.cpp
  PCA9548ACom.cpp

  SPICom.cpp
  SPIDevCom.cpp

  ComIOException.cpp
  NotSupportedException.cpp
  ChecksumException.cpp
  OutOfRangeException.cpp

  CalibratedDevice.cpp

  ClimateSensor.cpp
  #BME280.cpp
  HIH6130.cpp
  HIH4000.cpp
  HTS221.cpp
  SHT85.cpp
  Si7021.cpp  
  NTCSensor.cpp
  PtSensor.cpp

  DACDevice.cpp
  DAC5571.cpp
  DAC5574.cpp
  MCP4801.cpp
  AD56X9.cpp

  ADCDevice.cpp
  AD799X.cpp
  MAX11619.cpp
  MCP3425.cpp
  LTC2451.cpp
  MCP3428.cpp
  ADCDevComuino.cpp

  IOExpander.cpp
  MCP23008.cpp
  MCP23017.cpp

  MuxDevice.cpp
  PGA11x.cpp

  Potentiometer.cpp
  AD5245.cpp

  AMAC.cpp

  DeviceCalibration.cpp
  DummyCalibration.cpp
  LinearCalibration.cpp
  FileCalibration.cpp  
  )
target_include_directories(DevCom PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})
target_link_libraries(DevCom PUBLIC Com Utils)

#
# Optional dependencies
if ( ${ENABLE_FTDI} )
  target_sources(DevCom
    PRIVATE
    MPSSEChip.cpp
    FT232H.cpp
    I2CFTDICom.cpp
    )

  target_include_directories (DevCom PRIVATE ${LIBFTDI1_INCLUDE_DIR} ${LIBMPSSE_INCLUDE_DIR} )
  target_link_libraries (DevCom PRIVATE ${LIBFTDI1_LIBRARIES} ${LIBMPSSE_LIBRARIES} )
else()
  message("skipping FTDICom due to missing libftdi1 or libmpsse")
  message(" libftdi1 = ${LIBFTDI1_FOUND}")
  message(" libmpsse = ${LIBMPSSE_FOUND}")
endif()

set_target_properties(DevCom PROPERTIES VERSION ${labRemote_VERSION_MAJOR}.${labRemote_VERSION_MINOR})
install(TARGETS DevCom)

add_subdirectory(examples)
