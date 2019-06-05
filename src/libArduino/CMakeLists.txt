#
# Prepare the library

# Add the headers
include_directories( ${CMAKE_CURRENT_SOURCE_DIR} )
include_directories( ${CMAKE_CURRENT_SOURCE_DIR}/../libCom/ )
include_directories( ${CMAKE_CURRENT_SOURCE_DIR}/../libUtils/ )

#link_directories( ${CMAKE_BINARY_DIR}/lib )

# Add all *.c* files as source code
set(SrcFiles ArduinoCom.cpp)

add_library(Arduino SHARED ${SrcFiles})
add_dependencies(Arduino COM)
target_link_libraries(Arduino COM)
