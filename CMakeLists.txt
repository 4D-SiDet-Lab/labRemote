cmake_minimum_required (VERSION 3.12)

cmake_policy(SET CMP0077 NEW)
# https://cmake.org/cmake/help/git-stage/policy/CMP0077.html
# CMP0077 is a policy about cached values for options
# -- something about the decision what to do when
#    the same variable name is provided on command line and it is also cached
#    (probably I misundertood them, because it seems obvious what to do in that case)
# NEW is the policy in cmake 3.13 and above and it is more reasonable than the OLD one
# we need it for the 
# option(BUILD_DOC "Build documentation" ON)
# in doc/CMakeLists.txt

project (labRemote
  DESCRIPTION "Library for controlling laboratory equipment.")

# The version number.
set (labRemote_VERSION_MAJOR 1)
set (labRemote_VERSION_MINOR 0)

# Nicer structure for binary files
set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/lib)
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/lib)
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)

set(CMAKE_MODULE_PATH ${CMAKE_MODULE_PATH} "${CMAKE_CURRENT_SOURCE_DIR}/cmake/")

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_MACOSX_RPATH 1)

# Allow internal or external JSON library
option(USE_EXTERNAL_JSON "Use an external nlohmann JSON library" OFF)

option(USE_PYTHON "Make python bindings" OFF)

# Source code
add_subdirectory(src)
add_subdirectory(doc)
