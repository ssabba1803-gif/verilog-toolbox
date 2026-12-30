#pragma once
#include <QString>
#include <QVector>
#include "types/StubTypes.h"

namespace stub {

struct GenOptions {
  QString clock;
  QString reset;
  bool resetActiveLow = true;
  QVector<OutputSetting> outputs;
  QString sourceLabel;
};

// 모듈 헤더·포트는 그대로 두고 본문만 출력 고정/1-clk FF/직결로 바꾼다.
QString generateStub(const StubDesign& design, const GenOptions& opt);
// 설정 목록에서 port 이름의 설정을 찾는다(없으면 기본 0 고정).
OutputSetting settingFor(const QVector<OutputSetting>& list,
                         const QString& port);

}  // namespace stub
