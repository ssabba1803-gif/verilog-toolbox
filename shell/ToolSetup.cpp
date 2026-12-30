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
  registry.add("signal_tracer", "Signal Tracer",
               "qrc:/qt/qml/StUi/StPage.qml");
}
