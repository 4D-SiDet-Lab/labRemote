# add executables
file(GLOB tools [a-zA-Z]*.cpp)

foreach(target ${tools})
  get_filename_component(execname ${target} NAME_WE)
  get_filename_component(srcfile ${target} NAME)

  add_executable(${execname})
  target_sources(${execname} PRIVATE ${srcfile})
  target_link_libraries(${execname} PRIVATE Com PS Meter Load DataSink DevCom Utils EquipConf)

  if( ${libScope_FOUND} )
    target_link_libraries(${execname} PRIVATE Scope)
    target_compile_definitions(${execname} PRIVATE SCOPE=1)
  endif()

  INSTALL(TARGETS ${execname})
endforeach()
#
# use linux gpib class if package is installed
if ( ${ENABLE_GPIB} )
  target_compile_definitions(gpibscan PRIVATE LINUXGPIB=1)
  target_link_libraries (gpibscan PRIVATE ${LIBGPIB_LIBRARIES} )
else()
  message("skipping linux-GPIB code due to missing libgpib")
  message(" libgpib = ${LIBGPIB_FOUND}")
endif()
