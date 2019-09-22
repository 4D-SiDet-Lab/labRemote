add_library(PS SHARED)
target_sources(PS
  PRIVATE
  AgilentPs.cpp
  SorensenPs.cpp
  RigolDP832.cpp
  Keithley24XX.cpp
  TTIMX180TPPs.cpp
  TTITSX1820PPs.cpp
  Bk16XXPs.cpp
  )
target_link_libraries(PS PRIVATE Com Utils)
target_include_directories(PS PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})
