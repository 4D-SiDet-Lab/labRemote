add_library(Chiller SHARED)
target_sources(Chiller
  PRIVATE
  IChiller.cpp
  ChillerRegistry.cpp
  HuberChiller.cpp
  SPSRC211.cpp
  PolySciLM.cpp
  Julabo.cpp
  HuberComGate.cpp
  )
target_link_libraries(Chiller PRIVATE Com Utils)
target_include_directories(Chiller PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})

set_target_properties(Chiller PROPERTIES VERSION ${labRemote_VERSION_MAJOR}.${labRemote_VERSION_MINOR})
install(TARGETS Chiller)
