#include <QCoreApplication>
#include <QGuiApplication>
#include <QQmlApplicationEngine>
#include <QQmlContext>
#include <QString>
#include <QVariantMap>
#include <cstdio>
#ifdef _WIN32
#include <windows.h>
#endif
#include "ToolRegistry.h"
#include "ToolboxMeta.h"
#include "WorkspaceController.h"
#include "backend/ApbAppController.h"
#include "backend/ApbDiffController.h"
#include "backend/BypassAppController.h"
#include "backend/MemAppController.h"
#include "backend/TbAppController.h"
#include "backend/TopAppController.h"
#include "backend/VpeAppController.h"
#include "backend/VpeDiffController.h"
namespace {
void enableUtf8Console() {
#ifdef _WIN32
  SetConsoleOutputCP(CP_UTF8);
  SetConsoleCP(CP_UTF8);
#endif
}
// 처리한 인자면 종료 코드 0, 모르는 인자면 -1을 돌려준다.
int handleArgs(const QString& arg) {
  if (arg == "--version" || arg == "-v") {
    printf("%s %s\n", toolbox::kAppName, toolbox::kVersion); return 0;
  }
  if (arg == "--help" || arg == "-h") {
    printf("verilog_toolbox [-v|--version] [-h|--help]\n");
    return 0;
  }
  return -1;
}
}  // namespace
int main(int argc, char** argv) {
  enableUtf8Console();
  QGuiApplication app(argc, argv);
  const int argCode = (argc > 1)
      ? handleArgs(QString::fromLocal8Bit(argv[1])) : -1;
  if (argCode >= 0) { return argCode; }
  QCoreApplication::setOrganizationName(toolbox::kOrgName);
  QCoreApplication::setApplicationName("VerilogToolbox");
  VpeAppController portExtractor;
  VpeDiffController portDiffer;
  ApbAppController apbReg;
  ApbDiffController apbDiffer(&apbReg);
  TopAppController topBuilder;
  TbAppController tbController;
  BypassAppController bypassBuilder;
  MemAppController memWrapper;
  WorkspaceController workspace(&portExtractor, &apbReg, &topBuilder);
  ToolRegistry registry;
  registry.add("port_extractor", "Port Extractor", "Verilog → Excel 포트 추출",
               "qrc:/qt/qml/VpeUi/PortExtractorPage.qml");
  registry.add("apb_reg_generator", "APB Reg Generator", "레지스터 맵 엑셀 → RTL 생성",
               "qrc:/qt/qml/ApbUi/ApbRegGeneratorPage.qml");
  registry.add("top_builder", "Top Builder", "모듈 엑셀 폴더 → Top Verilog 생성",
               "qrc:/qt/qml/TopUi/TopBuilderPage.qml");
  registry.add("tb_generator", "TB 생성기", "테스트벤치 틀 자동 생성",
               "qrc:/qt/qml/TbUi/TbGeneratorPage.qml");
  registry.add("bypass_builder", "Bypass Module Builder",
               "지정 포트 직결 · PREADY=1 · 나머지 0 대체 모듈 생성",
               "qrc:/qt/qml/BypassUi/BypassPage.qml");
  registry.add("mem_wrapper", "메모리 래퍼 생성기",
               "`ifdef FPGA_MEM · Xilinx IP ↔ Verilog 래퍼 생성",
               "qrc:/qt/qml/MemUi/MemPage.qml");
  QQmlApplicationEngine engine;
  engine.rootContext()->setContextProperty("portExtractor", &portExtractor);
  engine.rootContext()->setContextProperty("portDiffer", &portDiffer);
  engine.rootContext()->setContextProperty("apbReg", &apbReg);
  engine.rootContext()->setContextProperty("apbDiffer", &apbDiffer);
  engine.rootContext()->setContextProperty("topBuilder", &topBuilder);
  engine.rootContext()->setContextProperty("tbController", &tbController);
  engine.rootContext()->setContextProperty("bypassBuilder", &bypassBuilder);
  engine.rootContext()->setContextProperty("memWrapper", &memWrapper);
  engine.rootContext()->setContextProperty("workspace", &workspace);
  engine.rootContext()->setContextProperty("toolRegistry", &registry);
  QVariantMap meta;
  meta.insert("version", QString::fromLatin1(toolbox::kVersion));
  engine.rootContext()->setContextProperty("toolboxMeta", meta);
  engine.loadFromModule("ToolboxShell", "Main");
  if (engine.rootObjects().isEmpty()) { return 1; }
  return app.exec();
}