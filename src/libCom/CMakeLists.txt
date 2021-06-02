add_library(Com SHARED)
target_sources(Com
  PRIVATE
  ComRegistry.cpp  
  ICom.cpp
  SerialCom.cpp
  TextSerialCom.cpp
  GPIBSerialCom.cpp
  CharDeviceCom.cpp
  LXICom.cpp
  )
target_link_libraries(Com PRIVATE Utils)
target_link_libraries(Com PUBLIC ${JSON_LIBS})
target_include_directories(Com PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})

#
# use linux gpib class if package is installed
if ( ${ENABLE_GPIB} )
  target_sources(Com
   PRIVATE
   GPIBNICom.cpp
   )
 target_link_libraries (Com PRIVATE ${LIBGPIB_LIBRARIES} )
else()
  message(STATUS "Skipping GPIBNICom due to missing libgpib (LIBGPIB_FOUND = ${LIBGPIB_FOUND})")
endif()

set_target_properties(Com PROPERTIES VERSION ${labRemote_VERSION_MAJOR}.${labRemote_VERSION_MINOR})
install(TARGETS Com PUBLIC_HEADER DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}/labRemote/Com)
