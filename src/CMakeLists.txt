#
# Check for recent compiler
if("${CMAKE_CXX_COMPILER_ID}" STREQUAL "GNU")
  if (CMAKE_CXX_COMPILER_VERSION VERSION_LESS 4.8)
    message(FATAL_ERROR "GCC version must be at least 4.8!")
  endif()
elseif ("${CMAKE_CXX_COMPILER_ID}" STREQUAL "Clang")
  if (CMAKE_CXX_COMPILER_VERSION VERSION_LESS 3.2)
    message(FATAL_ERROR "Clang version must be at least 3.2!")
  endif()
else()
  message(WARNING "You are using an unsupported compiler! Compilation has only been tested with Clang and GCC.")
endif()

if(CMAKE_BUILD_TYPE MATCHES Debug)
  add_compile_options(-g)
else()
  add_compile_options(-O2)
endif()

#
# Check dependencies

# Find libFTDI1
find_package ( LibFTDI1 )

# Find libmpsse
find_package ( libmpsse )

if ( (${LIBFTDI_FOUND}) AND (${LIBMPSSE_FOUND}) )
  set(ENABLE_FTDI 1)
else()
  message("Disabling FTDI code due to missing libftdi1 or libmpsse")
  message(" libftdi1 = ${LIBFTDI_FOUND}")
  message(" libmpsse = ${LIBMPSSE_FOUND}")
endif()

# Find nlohmann json or use integrated one
if (USE_EXTERNAL_JSON)
  find_package(nlohmann_json 3.2.0 REQUIRED)
  set(JSON_LIBS "nlohmann_json")
else()
  message("Using internal JSON library")
  #set(JSON_BuildTests OFF CACHE INTERNAL "")
  #add_subdirectory(nlohmann_json)
  include_directories( ${CMAKE_CURRENT_SOURCE_DIR}/nlohmann_json )
  set(JSON_LIBS "")  
endif()

#
# Add libraries
add_subdirectory(libPS)
add_subdirectory(libMeter)
add_subdirectory(libLoad)
add_subdirectory(libCom)
add_subdirectory(libDevCom)
add_subdirectory(libGalil)
add_subdirectory(libImageRec)
add_subdirectory(libZaber)
add_subdirectory(libWaferProb)
add_subdirectory(libScope)
add_subdirectory(libWaveFormGen)
add_subdirectory(libUtils)
add_subdirectory(libArduino)
add_subdirectory(libEquipConf)

#
# Add binaries
add_subdirectory(examples)
add_subdirectory(tools)
