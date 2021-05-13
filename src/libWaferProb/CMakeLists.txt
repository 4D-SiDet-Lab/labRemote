if(NOT ${ZABER_FOUND})
  message(STATUS "Disabling libWaferProb due to missing dependency (ZABER_FOUND = ${ZABER_FOUND})")
  set(libWaferProb_FOUND FALSE PARENT_SCOPE)
  return()
endif()

if ( NOT "${LIBGCLIB_FOUND}") # OR NOT ${ZABER_FOUND})
  message(STATUS "Disabling libWaferProb due to missing dependencies (LIBGCLIB_FOUND = ${LIBGCLIB_FOUND})")
  set(libWaferProb_FOUND FALSE PARENT_SCOPE)
  return()
endif()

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

target_link_libraries(WaferProb Zaber ${LIBGCLIB_LIBRARIES})

# Tell rest of labRemote that the library exists
set(libWaferProb_FOUND TRUE PARENT_SCOPE)
