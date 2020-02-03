#
# Prepare the library
add_library(Arduino SHARED)
target_sources(Arduino
  PRIVATE
  ArduinoCom.cpp
  )
target_link_libraries(Arduino PRIVATE Com)
target_include_directories(Arduino PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})
