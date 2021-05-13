##
## function to check that the directories have contents, to be a bit smarter
## about those cases when the submodules were not also checked out
##
function(DIR_NOT_EMPTY directory_path not_empty)
    file(GLOB files_in_dir "${directory_path}/*")
    if("${files_in_dir}" STREQUAL "")
        set(${not_empty} FALSE PARENT_SCOPE)
    else()
        set(${not_empty} TRUE PARENT_SCOPE)
    endif()
endfunction()

##
## nlohmann
##
if (USE_EXTERNAL_JSON)
    find_package(nlohmann_json 3.2.0 REQUIRED)
    set(JSON_LIBS "nlohmann_json")
else()
    set(json_ok TRUE)
    DIR_NOT_EMPTY(nlohmann_json json_ok)
    if(${json_ok})
        set(JSON_BuildTests OFF CACHE INTERNAL "")
        set(JSON_Install OFF CACHE INTERNAL "")
        add_subdirectory(nlohmann_json EXCLUDE_FROM_ALL)
        set(JSON_LIBS "nlohmann_json::nlohmann_json" PARENT_SCOPE)
    else()
        message(FATAL_ERROR "exts/nlohamnn_json directory is empty")
    endif()
endif()

##
## json-schema-validator
##
if (NOT USE_EXTERNAL_JSON)
    set(validator_ok TRUE)
    DIR_NOT_EMPTY(json-schema-validator validator_ok)
    if(${validator_ok})
        set(BUILD_SHARED_LIBS ON) # json-schema-validator is static by default
        set(BUILD_TESTS OFF)
        add_subdirectory(json-schema-validator EXCLUDE_FROM_ALL)
    else()
        message(FATAL_ERROR "exts/json-schema-validator directory is empty")
    endif()
endif()

##
## influxdb-cpp
##
if (NOT USE_EXTERNAL_INFLUXDBCPP)
    set(influxdbcpp_ok TRUE)
    DIR_NOT_EMPTY(influxdb-cpp influxdbcpp_ok)
    if(${influxdbcpp_ok})
        set(INFLUXDBCPP_INCLUDE_DIR ${CMAKE_CURRENT_SOURCE_DIR}/influxdb-cpp)
    else()
        message(STATUS "influxdb-cpp directory is empty")
    endif()
endif()
find_package(influxdbcpp)
# propagate these variables back up to the top level build
set(INFLUXDBCPP_INCLUDE_DIR ${INFLUXDBCPP_INCLUDE_DIR} PARENT_SCOPE)
set(INFLUXDBCPP_FOUND ${INFLUXDBCPP_FOUND} PARENT_SCOPE)


##
## labRemote python bindings requirements
##
if (USE_PYTHON)

    ##
    ## pybind11
    ##
    find_package(pybind11 QUIET)
    set(pybind11_FOUND ${pybind11_FOUND} PARENT_SCOPE)
    if(pybind11_FOUND)
        message(STATUS "Using external pybind11")
    else()
        set(pybind11_ok TRUE)
        DIR_NOT_EMPTY(pybind11 pybind11_ok)
        if(${pybind11_ok})
            message(STATUS "Using internal pybind11")
            add_subdirectory(pybind11 EXCLUDE_FROM_ALL)
        else()
            message(FATAL_ERROR "exts/pybind11 directory is empty")
        endif()
    endif()

    ##
    ## pybind11_json
    ##
    find_package(pybind11_json QUIET)
    set(pybind11_json_FOUND ${pybind11_json_FOUND} PARENT_SCOPE)
    if(pybind11_json_FOUND)
        message(STATUS "Using external pybind11_json")
    else()
        set(pybind11_json_ok TRUE)
        DIR_NOT_EMPTY(pybind11_json pybind11_json_ok)
        if(${pybind11_json_ok})
            message(STATUS "Using internal pybind11_json")
            add_subdirectory(pybind11_json EXCLUDE_FROM_ALL)
        else()
            message(FATAL_ERROR "exts/pybind11_json directory is empty")
        endif()
    endif()
    set(PYBIND_OK TRUE PARENT_SCOPE)
endif()

##
## Zaber
##
set(zaber_ok TRUE)
DIR_NOT_EMPTY(zaber zaber_ok)
if(${zaber_ok})
    add_library(Zaber SHARED)
    target_include_directories(Zaber PUBLIC zaber)
    target_sources(Zaber
        PRIVATE
        zaber/za_serial.c
    )
    set(ZABER_DIR ${CMAKE_CURRENT_SOURCE_DIR}/zaber PARENT_SCOPE)
    set(ZABER_FOUND TRUE PARENT_SCOPE)
else()
    message(STATUS "zaber directory is empty")
    set(ZABER_FOUND FALSE PARENT_SCOPE)
endif()
