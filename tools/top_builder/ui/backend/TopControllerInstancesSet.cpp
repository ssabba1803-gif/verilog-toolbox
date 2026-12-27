#include "backend/TopAppController.h"
#include "backend/TopInstanceUtil.h"

void TopAppController::setInstanceNames(const QString& fileName,
                                        const QString& namesCsv) {
  const top::FoundFile* found = instctl::findFound(last_.files, fileName);
  if (found == nullptr) { return; }
  top::InstanceOptions& o = instctl::ensureOption(instOpts_, fileName);
  const int count = instctl::clampCount(o.count);
  top::InstanceOptions baseOpt;
  baseOpt.count = count;
  const QStringList autoNames =
      top::effectiveInstanceNames(found->index, found->moduleName, baseOpt);
  const QStringList parts = namesCsv.split(',', Qt::KeepEmptyParts);
  QStringList custom;
  bool autoSame = true;
  bool allEmpty = true;
  for (int k = 0; k < count; ++k) {
    const QString v = parts.value(k).trimmed();
    custom << v;
    if (v != autoNames.value(k)) { autoSame = false; }
    if (!v.isEmpty()) { allEmpty = false; }
  }
  o.names = (autoSame || allEmpty) ? QStringList() : custom;
  optionChanged(fileName);
}

void TopAppController::setNetAutoNumber(const QString& fileName,
                                        bool enabled) {
  instctl::ensureOption(instOpts_, fileName).autoNumber = enabled;
  optionChanged(fileName);
}

void TopAppController::setShareClockReset(const QString& fileName,
                                          bool enabled) {
  instctl::ensureOption(instOpts_, fileName).shareClockReset = enabled;
  optionChanged(fileName);
}

void TopAppController::setBypass(const QString& fileName, bool enabled) {
  instctl::ensureOption(instOpts_, fileName).bypass = enabled;
  optionChanged(fileName);
}
