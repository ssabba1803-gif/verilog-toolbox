#pragma once
#include <QString>
#include <QVector>
#include "matcher/AutoMatch.h"
#include "parser/RowValidator.h"
#include "test_util.h"

namespace amtest {

inline top::InputRow blank(int row, const QString& dir, const QString& width,
                           const QString& signal) {
  top::InputRow r;
  r.excelRow = row;
  r.direction = dir;
  r.bitDepth = width;
  r.signal = signal;
  r.valid = true;
  r.autoFill = true;
  return r;
}

inline top::ModuleSource module(int index, const QString& name,
                                const QVector<top::InputRow>& rows) {
  top::ModuleSource m;
  m.index = index;
  m.moduleName = name;
  m.instanceName = top::instanceNameFor(index, name);
  m.fileName = QString("su%1_%2.xlsx").arg(index).arg(name);
  m.rows = rows;
  return m;
}

inline void validateFilled(QVector<top::ModuleSource>& mods) {
  QVector<top::SourceError> errs;
  for (top::ModuleSource& m : mods) {
    for (top::InputRow& r : m.rows) {
      if (!r.autoFill) { top::validateRow(r, m.fileName, errs); }
    }
  }
}

}  // namespace amtest
