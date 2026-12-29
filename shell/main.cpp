#include <QCoreApplication>
#include <QGuiApplication>
#include <QIcon>
#include <QQmlApplicationEngine>
#include <QQmlContext>
#include <QString>
#include <QVariantMap>
#include "FontSetup.h"
#include "ShellArgs.h"
#include "ToolRegistry.h"
#include "ToolSetup.h"
#include "ToolboxMeta.h"
#include "backend/ApbAppController.h"
#include "backend/ApbDemuxAppController.h"
#include "backend/ApbDiffController.h"
#include "backend/HierAppController.h"
#include "backend/MemAppController.h"
#include "backend/StAppController.h"
#include "backend/TbAppController.h"
#include "backend/TopAppController.h"
#include "backend/VpeAppController.h"

int main(int argc, char** argv) {
  toolbox_shell::enableUtf8Console();
  QGuiApplication app(argc, argv);
  toolbox_shell::applyToolboxFont(app);
  // 창·작업표시줄·Alt+Tab 아이콘(리소스는 shell/CMakeLists.txt의 qt_add_qml_module).
  app.setWindowIcon(QIcon(QStringLiteral(
      ":/qt/qml/ToolboxShell/resources/icon.png")));
  const int argCode = (argc > 1)
      ? toolbox_shell::handleArgs(QString::fromLocal8Bit(argv[1])) : -1;
  if (argCode >= 0) { return argCode; }
  toolbox_shell::PopupRequest popup;
  QString popupErr;
  const bool hasPopup = toolbox_shell::parsePopupArgs(
      QCoreApplication::arguments(), popup, popupErr);
  if (!popupErr.isEmpty()) {
    fprintf(stderr, "%s\n", popupErr.toLocal8Bit().constData());
    return 2;
  }
  // 알 수 없는 인자는 조용히 무시하지 않고 사용법을 알리고 종료 코드 2.
  if (argc > 1 && !hasPopup) {
    fprintf(stderr, "알 수 없는 인자입니다: %s\n%s",
            argv[1], toolbox_shell::usageText());
    return 2;
  }
  QCoreApplication::setOrganizationName(toolbox::kOrgName);
  QCoreApplication::setApplicationName("VerilogToolbox");
  VpeAppController portExtractor;
  ApbAppController apbReg;
  ApbDiffController apbDiffer(&apbReg);
  ApbDemuxAppController apbDemux;
  TopAppController topBuilder;
  TbAppController tbController;
  MemAppController memWrapper;
  HierAppController hierExtractor;
  StAppController signalTracer(&hierExtractor);
  ToolRegistry registry;
  registerAllTools(registry);
  QQmlApplicationEngine engine;
  engine.rootContext()->setContextProperty("portExtractor", &portExtractor);
  engine.rootContext()->setContextProperty("apbReg", &apbReg);
  engine.rootContext()->setContextProperty("apbDiffer", &apbDiffer);
  engine.rootContext()->setContextProperty("apbDemux", &apbDemux);
  engine.rootContext()->setContextProperty("topBuilder", &topBuilder);
  engine.rootContext()->setContextProperty("tbController", &tbController);
  engine.rootContext()->setContextProperty("memWrapper", &memWrapper);
  engine.rootContext()->setContextProperty("hierExtractor", &hierExtractor);
  engine.rootContext()->setContextProperty("signalTracer", &signalTracer);
  engine.rootContext()->setContextProperty("toolRegistry", &registry);
  QVariantMap meta;
  meta.insert("version", QString::fromLatin1(toolbox::kVersion));
  engine.rootContext()->setContextProperty("toolboxMeta", meta);
  engine.rootContext()->setContextProperty("popupMode", hasPopup);
  engine.rootContext()->setContextProperty("popupToolId", popup.toolId);
  engine.rootContext()->setContextProperty("popupPath", popup.path);
  engine.loadFromModule("ToolboxShell", "Main");
  if (engine.rootObjects().isEmpty()) { return 1; }
  return app.exec();
}
