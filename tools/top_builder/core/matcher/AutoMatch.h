#pragma once
#include <QString>
#include <QStringList>
#include <QVector>
#include "types/TopModel.h"

namespace top {

// 자동 매칭 결과 요약. matched는 채운 행 수, unresolved는 수동 확인이
// 필요한(비워 둔) 행 수다.
struct AutoMatchSummary {
  int matched = 0;
  int unresolved = 0;
  QStringList notes;
};

// Top Net Name과 Top Type이 모두 비어(autoFill) 있는 행만 같은 Signal Name
// 규칙으로 채운다. 기존에 값이 있는 행은 건드리지 않는다.
AutoMatchSummary applyAutoMatch(QVector<ModuleSource>& modules);

}  // namespace top
