#
# check json schema
add_executable(check_json_schema)
target_sources(check_json_schema PRIVATE check_json_schema.cpp)
target_link_libraries(check_json_schema PRIVATE Utils nlohmann_json_schema_validator)
install(TARGETS check_json_schema)

#
# ftdi_setidentity
if ( ${ENABLE_FTDI} )
  add_executable(ftdi_setidentity)
  target_sources(ftdi_setidentity PRIVATE ftdi_setidentity.cpp)
  target_include_directories(ftdi_setidentity PRIVATE ${LIBFTDI1_INCLUDE_DIR} )
  target_link_libraries(ftdi_setidentity PRIVATE Utils ${LIBFTDI1_LIBRARIES})
  install(TARGETS ftdi_setidentity)
endif()

# ftdi_list
if ( ${ENABLE_FTDI} )
  add_executable(ftdi_list)
  target_sources(ftdi_list PRIVATE ftdi_list.cpp)
  target_include_directories(ftdi_list PRIVATE ${LIBFTDI1_INCLUDE_DIR} ${LIBUSB_1_INCLUDE_DIRS})
  target_link_libraries(ftdi_list PRIVATE Utils ${LIBFTDI1_LIBRARIES} ${LIBUSB_1_LIBRARIES})
  install(TARGETS ftdi_list)
endif()

#
# powersupply
add_executable(powersupply)
target_sources(powersupply PRIVATE powersupply.cpp)
target_link_libraries(powersupply PRIVATE Utils Com PS EquipConf)
install(TARGETS powersupply)

#
# CAENSY5527_loop
if ( ${CAENHVWRAPPER_FOUND} )
  add_executable(CAENSY5527_loop)
  target_sources(CAENSY5527_loop PRIVATE CAENSY5527_loop.cpp)
  target_link_libraries(CAENSY5527_loop PRIVATE Utils Com PS EquipConf)
  install(TARGETS CAENSY5527_loop)
else()
  message(STATUS "Skipping CAENSY5527_loop due to missing CAENHVWrapper")
endif()

#
# meter
add_executable(meter)
target_sources(meter PRIVATE meter.cpp)
target_link_libraries(meter PRIVATE Utils Com Meter EquipConf)
install(TARGETS meter)

#
# NTC
add_executable(TfromNTC)
target_sources(TfromNTC PRIVATE TfromNTC.cpp)
target_link_libraries(TfromNTC PRIVATE Utils Com DevCom Meter EquipConf)
install(TARGETS TfromNTC)

#
# listSupportedPS
add_executable(listSupportedPS)
target_sources(listSupportedPS PRIVATE listSupportedPS.cpp)
target_link_libraries(listSupportedPS PRIVATE Utils PS EquipConf)
install(TARGETS listSupportedPS)

#
# listSupportedMeter
add_executable(listSupportedMeter)
target_sources(listSupportedMeter PRIVATE listSupportedMeter.cpp)
target_link_libraries(listSupportedMeter PRIVATE Utils Meter EquipConf)
install(TARGETS listSupportedMeter)

#
# listSupportedDevices
add_executable(listSupportedDevices)
target_sources(listSupportedDevices PRIVATE listSupportedDevices.cpp)
target_link_libraries(listSupportedDevices PRIVATE Utils DevCom)
install(TARGETS listSupportedDevices)

#
# chiller
add_executable(chiller)
target_sources(chiller PRIVATE chiller.cpp)
target_link_libraries(chiller PRIVATE Utils Chiller Com EquipConf)
install(TARGETS chiller)

#
# listSupportedChiller
add_executable(listSupportedChillers)
target_sources(listSupportedChillers PRIVATE listSupportedChillers.cpp)
target_link_libraries(listSupportedChillers PRIVATE Utils Chiller EquipConf)
install(TARGETS listSupportedChillers)

#
# ps_monitor
add_executable(ps_monitor)
target_sources(ps_monitor PRIVATE ps_monitor.cpp)
target_link_libraries(ps_monitor PRIVATE Utils PS EquipConf)
install(TARGETS ps_monitor)

#
# arduino_eeprom
add_executable(arduino_eeprom)
target_sources(arduino_eeprom PRIVATE arduino_eeprom.cpp)
target_link_libraries(arduino_eeprom PRIVATE Utils DevCom)
install(TARGETS arduino_eeprom)

#
# gpibscan
add_executable(gpibscan)
target_sources(gpibscan PRIVATE gpibscan.cpp)
target_link_libraries(gpibscan PRIVATE Utils Com)
install(TARGETS gpibscan)

# use linux gpib class if package is installed
if ( ${ENABLE_GPIB} )
  message("gpibscan: enabling linux-GPIB code")
  target_compile_definitions(gpibscan PRIVATE LINUXGPIB=1)
  target_link_libraries (gpibscan PRIVATE ${LIBGPIB_LIBRARIES} )
endif()
