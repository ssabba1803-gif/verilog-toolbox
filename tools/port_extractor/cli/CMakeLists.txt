add_executable(vpe_cli
  "main.cpp"
  "OutputPrint.h"
  "OutputPrint.cpp"
  "CliOptions.h"
  "CliOptions.cpp"
  "CliOut.cpp"
)
set_target_properties(vpe_cli PROPERTIES OUTPUT_NAME port_extract)
target_link_libraries(vpe_cli PRIVATE vpe_core toolbox_shared Qt6::Core)
