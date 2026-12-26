#pragma once
#include <QString>
#include <QVector>
#include "types/LintWarning.h"
#include "types/TopModel.h"

namespace top {

// 이름 패턴 기반 판별(합성·정밀 CDC 검사가 아니다).
inline bool isClockName(const QString& name) {
  const QString n = name.toLower();
  return n.contains(QStringLiteral("clk")) ||
         n.contains(QStringLiteral("clock"));
}

inline bool isResetName(const QString& name) {
  const QString n = name.toLower();
  return n.contains(QStringLiteral("rst")) ||
         n.contains(QStringLiteral("reset")) ||
         n.contains(QStringLiteral("presetn"));
}

inline bool isClockResetName(const QString& name) {
  return isClockName(name) || isResetName(name);
}

// 명백한 실수 의심 항목을 조립을 막지 않는 경고(LintWarning)로 돌려준다.
QVector<LintWarning> checkClockResetLint(
    const QVector<ModuleSource>& modules);

}  // namespace top
