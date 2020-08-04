add_library(Chiller SHARED)
target_sources(Chiller
  PRIVATE
  IChiller.cpp
  PolySciLM.cpp
  )
target_link_libraries(Chiller PRIVATE Com Utils)
target_include_directories(Chiller PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})

