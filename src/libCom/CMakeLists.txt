add_library(Com SHARED)
target_sources(Com
  PRIVATE
  ComRegistry.cpp  
  ICom.cpp
  SerialCom.cpp
  TextSerialCom.cpp
  GPIBSerialCom.cpp
  CharDeviceCom.cpp
  )

target_link_libraries(Com PRIVATE Utils libClassRegistry)
target_link_libraries(Com PUBLIC ${JSON_LIBS})
target_include_directories(Com PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})
