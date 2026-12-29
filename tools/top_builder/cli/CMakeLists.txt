add_executable(top_cli
  "main.cpp"
)
set_target_properties(top_cli PROPERTIES OUTPUT_NAME top_build)
target_link_libraries(top_cli PRIVATE top_core top_verify toolbox_shared
                      Qt6::Core)
