#
# Prepare the library

# Add the headers
include_directories( ${CMAKE_CURRENT_SOURCE_DIR}/../libPS/ )
include_directories( ${CMAKE_CURRENT_SOURCE_DIR}/../libCom/ )

link_directories( ${CMAKE_BINARY_DIR}/lib )

# Add all *.c* files as source code
set(SrcFiles
  PowerSupplyRegistry.cpp
  ComRegistry.cpp)

# create target library
add_library(libClassRegistry SHARED ${SrcFiles})
target_link_libraries(libClassRegistry ${JSON_LIBS})
target_include_directories(libClassRegistry PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})

# Tell rest of labRemote that the library exists
set(libClassRegistry_FOUND TRUE PARENT_SCOPE)
