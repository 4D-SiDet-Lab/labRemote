file(GLOB REGISTER_PYTHON_MODULE_SRC
          CONFIGURE_DEPENDS
          "${PROJECT_SOURCE_DIR}/src/*/python.cpp"
          )

set(python_module_name _labRemote)
set(labremote_libs Com Utils PS EquipConf DataSink DevCom Chiller Meter nlohmann_json_schema_validator)

pybind11_add_module(${python_module_name} module.cpp ${REGISTER_PYTHON_MODULE_SRC})
target_link_libraries(${python_module_name} PRIVATE ${labremote_libs} pybind11_json)

if (SKBUILD)
    # install the compiled python module in src/labRemote to be picked up by the python wheels setup
    install(TARGETS ${python_module_name} LIBRARY DESTINATION src/labRemote)
    # co-locate all dependent shared libaries alongside where we put the python wrapper
    install(TARGETS ${labremote_libs} LIBRARY DESTINATION src/labRemote)

    # Set the RPATH
    if (APPLE)
      set(rpath "@loader_path")
    else()
      set(rpath "$ORIGIN")
    endif()
    set_target_properties(${python_module_name} ${labremote_libs} PROPERTIES INSTALL_RPATH ${rpath})
endif()
