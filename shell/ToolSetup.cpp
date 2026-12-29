#include "ToolSetup.h"
#include "ToolRegistry.h"

void registerAllTools(ToolRegistry& registry) {
  registry.add("port_extractor", "Port Ext",
               "qrc:/qt/qml/VpeUi/PortExtractorPage.qml");
  registry.add("top_builder", "Top Gen",
               "qrc:/qt/qml/TopUi/TopBuilderPage.qml");
  registry.add("tb_generator", "TB Gen",
               "qrc:/qt/qml/TbUi/TbGeneratorPage.qml");
  registry.add("apb_reg_generator", "APB Reg Gen",
               "qrc:/qt/qml/ApbUi/ApbRegGeneratorPage.qml");
  registry.add("apb_demux_gen", "APB Demux Gen",
               "qrc:/qt/qml/AdgUi/ApbDemuxPage.qml");
  registry.add("mem_wrapper", "Mem Wrap Gen",
               "qrc:/qt/qml/MemUi/MemPage.qml");
  registry.add("hierarchy_extractor", "Hier Tree",
               "qrc:/qt/qml/HierUi/HierPage.qml");
  registry.add("signal_tracer", "Signal Tracer",
               "qrc:/qt/qml/StUi/StPage.qml");
}
