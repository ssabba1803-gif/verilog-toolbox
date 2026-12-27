#include "generator/GenFormat.h"
#include "parser/TokenRules.h"

namespace top {
namespace gen {
namespace {
QString numericRange(qlonglong width) {
  if (width <= 1) { return QString(); }
  return QString("[%1:0]").arg(width - 1);
}
}  // namespace

QString widthRange(const QString& bitDepth) {
  const QString text = bitDepth.trimmed();
  if (isAllDigits(text)) { return numericRange(text.toLongLong()); }
  if (isSimpleName(text)) { return QString("[%1-1:0]").arg(text); }
  return QString("[(%1)-1:0]").arg(text);
}

QString portDecl(const QString& topType, const QString& bitDepth,
                 const QString& name) {
  const QString dir = (topType == "input") ? QString("input ")
                                           : QString("output");
  const QString range = widthRange(bitDepth);
  if (range.isEmpty()) { return QString("  %1 %2").arg(dir, name); }
  return QString("  %1 %2 %3").arg(dir, range, name);
}

QString wireDecl(const QString& bitDepth, const QString& name) {
  const QString range = widthRange(bitDepth);
  if (range.isEmpty()) { return QString("  wire %1;").arg(name); }
  return QString("  wire %1 %2;").arg(range, name);
}

QString effectiveModuleName(const ModuleSource& module) {
  return module.bypass ? module.moduleName + "_bypass" : module.moduleName;
}

}  // namespace gen
}  // namespace top
