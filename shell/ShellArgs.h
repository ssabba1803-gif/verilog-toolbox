#pragma once
#include <QString>

namespace toolbox_shell {

// Windows 콘솔을 UTF-8로 바꾼다.
void enableUtf8Console();
// 처리한 인자면 종료 코드 0, 모르는 인자면 -1을 돌려준다.
int handleArgs(const QString& arg);

}  // namespace toolbox_shell
