if ( NOT "${libGalil_FOUND}" )
  message(STATUS "Disabling libWaferProb due to missing dependencies (libGalil_FOUND = ${libGalil_FOUND})")

  set(libWaferProb_FOUND FALSE PARENT_SCOPE)
  return()
endif()

#
#
add_library(WaferProb SHARED)
target_sources(WaferProb
  PRIVATE
  ControllerBase.cpp
  ControllerGalil.cpp
  ControllerZaber.cpp
  Handler.cpp    
  Helper.cpp
  MotionController.cpp
  )

target_link_libraries(WaferProb Galil Zaber)

# Tell rest of labRemote that the library exists
set(libWaferProb_FOUND TRUE PARENT_SCOPE)
