add_library(Utils SHARED)
target_sources(Utils
  PRIVATE
  Logger.cpp
  )
target_include_directories(Utils PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})
set(libUtils_FOUND TRUE PARENT_SCOPE)