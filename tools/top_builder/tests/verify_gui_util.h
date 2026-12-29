#pragma once
#include <QGuiApplication>
#include <QtGlobal>

namespace vtest {

// 테스트 프로세스에 하나만 두는 헤드리스(offscreen) GUI 앱.
inline void ensureGuiApp() {
  static int argc = 1;
  static char name[] = "top_tests";
  static char* argv[] = {name, nullptr};
  static QGuiApplication* app = nullptr;
  if (app != nullptr) { return; }
  qputenv("QT_QPA_PLATFORM", "offscreen");
  // Windows 기본 스타일은 TextArea background 커스터마이즈를 경고한다.
  qputenv("QT_QUICK_CONTROLS_STYLE", "Basic");
  app = new QGuiApplication(argc, argv);
}

}  // namespace vtest
