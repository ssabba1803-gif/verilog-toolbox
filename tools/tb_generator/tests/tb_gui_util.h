#pragma once
#include <QGuiApplication>
#include <QtGlobal>

namespace tbguittest {

// 테스트 프로세스에 하나만 두는 헤드리스(offscreen) GUI 앱.
inline void ensureGuiApp() {
  static int argc = 1;
  static char name[] = "tb_tests";
  static char* argv[] = {name, nullptr};
  static QGuiApplication* app = nullptr;
  if (app != nullptr) { return; }
  qputenv("QT_QPA_PLATFORM", "offscreen");
  qputenv("QT_QUICK_CONTROLS_STYLE", "Basic");
  app = new QGuiApplication(argc, argv);
}

}  // namespace tbguittest
