#pragma once
class QGuiApplication;

namespace toolbox_shell {

// 한국어가 자연스러운 산세리프 글꼴을 앱 전체 기본 글꼴로 고른다.
// 설치된 첫 후보를 사용하고, 없으면 Qt 기본 글꼴을 유지한다.
void applyToolboxFont(QGuiApplication& app);

}  // namespace toolbox_shell
