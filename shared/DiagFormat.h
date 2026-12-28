#pragma once
#include <QString>
#include "ErrorHint.h"

// 상세 진단 문구: [배지] 파일:줄:열 / 원인(분류 + 원문) / 문제 코드 줄 / 해결.
namespace toolbox {

inline QString whereOf(const QString& file, int line, int column) {
  QString w = file;
  if (line > 0) { w += QStringLiteral(":") + QString::number(line); }
  if (column > 0) { w += QStringLiteral(":") + QString::number(column); }
  return w;
}

inline QString formatDiagDetail(const QString& badge, const QString& where,
                                const QString& cause, const QString& raw,
                                const QString& snippet,
                                const QString& solution) {
  QString out = badge;
  if (!where.isEmpty()) { out += QStringLiteral(" ") + where; }
  QString causeLine = cause;
  if (!raw.isEmpty() && !cause.contains(raw)) {
    causeLine += causeLine.isEmpty() ? raw
                                     : QStringLiteral(" — ") + raw;
  }
  if (!causeLine.isEmpty()) {
    out += QStringLiteral("\n원인: ") + causeLine;
  }
  if (!snippet.isEmpty()) {
    out += QStringLiteral("\n코드: ") + snippet;
  }
  if (!solution.isEmpty()) {
    out += QStringLiteral("\n") + solveLine(solution);
  }
  return out;
}

}  // namespace toolbox
