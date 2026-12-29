#pragma once
#include <QString>
#include <QStringList>

namespace toolbox_shell {

// Windows 콘솔을 UTF-8로 바꾼다.
void enableUtf8Console();
// --version/--help 같은 단일 인자를 처리하면 0, 아니면 -1.
int handleArgs(const QString& arg);
// --help 출력에 쓰는 사용법 문구.
const char* usageText();

// Sol Editor 우클릭 연동: verilog_toolbox --popup <tool> <path>
struct PopupRequest {
  bool popup = false;
  QString toolId;  // 정규화된 도구 id (예: port_extractor)
  QString path;    // 자동으로 열 대상 파일/폴더
};

// argv 전체에서 --popup <tool> <path>를 찾는다.
// popup이면 true. 인자가 잘못되면 error에 안내를 담고 false를 돌려준다.
bool parsePopupArgs(const QStringList& args, PopupRequest& out,
                    QString& error);
// "port_ext"/"port_extractor"/"Port Ext" 같은 표기를 표준 id로 바꾼다.
// 모르는 도구면 빈 문자열.
QString normalizeToolId(const QString& raw);

}  // namespace toolbox_shell
