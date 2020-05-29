#
# Prepare the library

# Add the headers
include_directories( ${CMAKE_CURRENT_SOURCE_DIR}/../libPS/ )
include_directories( ${CMAKE_CURRENT_SOURCE_DIR}/../libCom/ )
include_directories( ${CMAKE_CURRENT_SOURCE_DIR}/../libClassRegistry/ )

link_directories( ${CMAKE_BINARY_DIR}/lib )

# Add all *.c* files as source code
set(SrcFiles
  EquipConf.cpp)

# create target library
add_library(EquipConf SHARED ${SrcFiles})

target_link_libraries(EquipConf PUBLIC Utils PS Com ${JSON_LIBS})
target_include_directories(EquipConf PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})

# Tell rest of labRemote that the library exists
set(libEquipConf_FOUND TRUE PARENT_SCOPE)
