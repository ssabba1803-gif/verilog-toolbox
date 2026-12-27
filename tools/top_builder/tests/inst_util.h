#pragma once
#include <QString>
#include <QVector>
#include "builder/InstanceExpand.h"
#include "ErrorHint.h"
#include "test_util.h"

namespace instutil {

inline QVector<top::ModuleSource> expandOne(
    const top::ModuleSource& def, const top::InstanceOptions& opt,
    QVector<top::SourceError>& errors) {
  QMap<QString, top::InstanceOptions> opts;
  opts.insert(def.fileName, opt);
  return top::expandModuleInstances({def}, opts, errors);
}

inline bool hasTargetError(const QVector<top::SourceError>& errors,
                           const QString& needle,
                           toolbox::ErrorTarget target) {
  for (const top::SourceError& e : errors) {
    if (e.cause.contains(needle) && e.target == target) { return true; }
  }
  return false;
}

inline bool hasSettingsError(const QVector<top::SourceError>& errors,
                             const QString& needle) {
  return hasTargetError(errors, needle, toolbox::ErrorTarget::Settings);
}

inline bool hasExcelError(const QVector<top::SourceError>& errors,
                          const QString& needle) {
  return hasTargetError(errors, needle, toolbox::ErrorTarget::ExcelFile);
}

}  // namespace instutil
