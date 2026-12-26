add_subdirectory(core)

if(TOOLBOX_BUILD_GUI)
  add_subdirectory(ui)
endif()

if(TOOLBOX_BUILD_CLI)
  add_subdirectory(cli)
endif()

if(TOOLBOX_BUILD_TESTS)
  add_subdirectory(tests)
endif()
