add_library(Com SHARED)
target_sources(Com
  PRIVATE
  SerialCom.cpp
  )
target_link_libraries(Com PRIVATE Utils)
target_include_directories(Com PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})
