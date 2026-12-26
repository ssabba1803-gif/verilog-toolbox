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
