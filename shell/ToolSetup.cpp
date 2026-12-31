#include "ToolSetup.h"
#include "ToolRegistry.h"

void registerAllTools(ToolRegistry& registry) {
  registry.add("port_extractor", "Port Ext",
               "qrc:/qt/qml/VpeUi/PortExtractorPage.qml");
  registry.add("top_builder", "Top Gen",
               "qrc:/qt/qml/TopUi/TopBuilderPage.qml");
  registry.add("tb_generator", "TB Gen",
               "qrc:/qt/qml/TbUi/TbGeneratorPage.qml");
  registry.add("stub_gen", "Stub Gen",
               "qrc:/qt/qml/StubUi/StubGenPage.qml");
  registry.add("hierarchy_extractor", "Hier Tree",
               "qrc:/qt/qml/HierUi/HierPage.qml");
  // Signal Tracer는 사이드바 최상위 메뉴가 아니라 Hier Tree 화면의
  // [Signal Tracer 열기] 버튼으로 들어가는 하위 화면이다(sidebar=false).
  // --popup signal_tracer 처럼 도구 ID로 여는 진입점은 그대로 남는다.
  registry.add("signal_tracer", "Signal Tracer",
               "qrc:/qt/qml/StUi/StPage.qml", false);
}
