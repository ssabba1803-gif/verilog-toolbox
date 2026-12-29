#pragma once
#include <QString>
#include <QVector>
#include "parser/FileNameRule.h"
#include "parser/RowValidator.h"
#include "types/TopError.h"
#include "types/TopModel.h"

namespace testutil {

inline top::InputRow makeRow(int excelRow, const QString& dir,
                             const QString& width, const QString& signal,
                             const QString& net, const QString& type) {
  top::InputRow row;
  row.excelRow = excelRow;
  row.direction = dir;
  row.bitDepth = width;
  row.signal = signal;
  row.topNet = net;
  row.topType = type;
  return row;
}

inline top::ModuleSource makeModule(int index, const QString& name,
                                    QVector<top::InputRow> rows,
                                    QVector<top::SourceError>& errors) {
  top::ModuleSource mod;
  mod.index = index;
  mod.moduleName = name;
  mod.instanceName = top::instanceNameFor(index, name);
  mod.fileName = QString("su%1_%2.xlsx").arg(index).arg(name);
  for (top::InputRow& row : rows) {
    validateRow(row, mod.fileName, errors);
  }
  mod.rows = rows;
  return mod;
}

// 컬럼 정렬 공백 차이를 무시하고 토큰·줄 내용이 들어 있는지 본다.
inline QString squeeze(const QString& s) {
  QString out;
  bool space = false;
  for (int i = 0; i < s.size(); ++i) {
    const QChar c = s.at(i);
    if (c == QLatin1Char(' ') || c == QLatin1Char('\t')) {
      space = true;
      continue;
    }
    if (space && c != QLatin1Char(',') && c != QLatin1Char(';') &&
        c != QLatin1Char(')') && !out.isEmpty()) {
      out += QLatin1Char(' ');
    }
    space = false;
    out += c;
  }
  return out;
}

inline bool hasCode(const QString& code, const QString& needle) {
  return squeeze(code).contains(squeeze(needle));
}

inline bool hasErrorContaining(const QVector<top::SourceError>& errors,
                               const QString& needle) {
  for (const top::SourceError& e : errors) {
    if (e.cause.contains(needle)) { return true; }
  }
  return false;
}

inline bool hasErrorAtRow(const QVector<top::SourceError>& errors, int row,
                          const QString& needle) {
  for (const top::SourceError& e : errors) {
    if (e.row == row && e.cause.contains(needle)) { return true; }
  }
  return false;
}

}  // namespace testutil
