add_library(DataSink SHARED)
target_sources(DataSink
  PRIVATE
  IDataSink.cpp
  ConsoleSink.cpp
  CSVSink.cpp
  DataSinkRegistry.cpp
  )
target_link_libraries(DataSink PRIVATE Utils)
target_link_libraries(DataSink PUBLIC ${JSON_LIBS})
target_include_directories(DataSink PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})
