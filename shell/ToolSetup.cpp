#include "ToolSetup.h"
#include "ToolRegistry.h"

void registerAllTools(ToolRegistry& registry) {
  registry.add("port_extractor", "Port Extractor", "Verilog → Excel 포트 추출",
               "qrc:/qt/qml/VpeUi/PortExtractorPage.qml");
  registry.add("apb_reg_generator", "APB Reg Generator",
               "레지스터 맵 엑셀 → RTL 생성",
               "qrc:/qt/qml/ApbUi/ApbRegGeneratorPage.qml");
  registry.add("top_builder", "Top Builder",
               "모듈 엑셀 폴더 → Top Verilog 생성",
               "qrc:/qt/qml/TopUi/TopBuilderPage.qml");
  registry.add("tb_generator", "TB Generator", "테스트벤치 틀 자동 생성",
               "qrc:/qt/qml/TbUi/TbGeneratorPage.qml");
  registry.add("bypass_builder", "Bypass Module Builder",
               "지정 포트 직결 · PREADY=1 · 나머지 0 대체 모듈 생성",
               "qrc:/qt/qml/BypassUi/BypassPage.qml");
  registry.add("mem_wrapper", "Memory Wrapper Generator",
               "`ifdef FPGA_MEM · Xilinx IP ↔ Verilog 래퍼 생성",
               "qrc:/qt/qml/MemUi/MemPage.qml");
  registry.add("hierarchy_extractor", "Hierarchy Extractor",
               "폴더·.f → 전체 계층 Excel · 문법 검사 .txt",
               "qrc:/qt/qml/HierUi/HierPage.qml");
  registry.add("signal_tracer", "Signal Tracer",
               "신호 Driver·Load 추적 · 미리보기 · PPT 도형 복사",
               "qrc:/qt/qml/StUi/StPage.qml");
}
