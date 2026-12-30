set(STUB_CORE_SOURCES
  "types/StubTypes.h"
  "types/StubTypes.cpp"
  "parser/StubText.h"
  "parser/StubText.cpp"
  "parser/StubScan.h"
  "parser/StubScan.cpp"
  "parser/StubWidth.h"
  "parser/StubWidth.cpp"
  "parser/StubWidthParse.cpp"
  "parser/StubPort.h"
  "parser/StubPort.cpp"
  "parser/StubParams.cpp"
  "parser/StubParser.h"
  "parser/StubParser.cpp"
  "classify/StubClassify.h"
  "classify/StubClassify.cpp"
  "classify/StubVideo.cpp"
  "generator/StubGenerator.h"
  "generator/StubEmit.h"
  "generator/StubGenerate.cpp"
  "generator/StubGenerator.cpp"
)

add_library(stub_core STATIC ${STUB_CORE_SOURCES})
target_include_directories(stub_core PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}")
target_link_libraries(stub_core PUBLIC Qt6::Core toolbox_shared)
