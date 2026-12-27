#include <QStringList>
#include "ErrorHint.h"
#include "generator/TbGenInternal.h"

namespace tb {
namespace gen {
namespace {

bool isClockName(const QString& lower) {
  return lower.contains(QLatin1String("clk")) ||
         lower.contains(QLatin1String("clock"));
}
bool isResetName(const QString& lower) {
  return lower.contains(QLatin1String("rst")) ||
         lower.contains(QLatin1String("reset"));
}
bool autoActiveLow(const QString& lower) {
  if (lower.endsWith(QLatin1String("_n")) ||
      lower.endsWith(QLatin1String("_b"))) { return true; }
  const bool startsRst = lower.startsWith(QLatin1String("rst")) ||
                         lower.startsWith(QLatin1String("reset"));
  if (lower.endsWith(QLatin1Char('n')) && startsRst) { return true; }
  return lower.startsWith(QLatin1Char('n')) &&
         (lower.contains(QLatin1String("rst")) ||
          lower.contains(QLatin1String("reset")));
}
const TbPort* findPort(const TbDesign& design, const QString& name) {
  for (const TbPort& p : design.ports) {
    if (p.name == name) { return &p; }
  }
  return nullptr;
}
const TbPort* choosePort(const TbDesign& design, const QString& overrideName,
                         bool wantClock, bool& byOverride) {
  byOverride = !overrideName.trimmed().isEmpty();
  if (byOverride) { return findPort(design, overrideName.trimmed()); }
  for (const TbPort& p : design.ports) {
    if (!p.isInput()) { continue; }
    const QString low = p.name.toLower();
    if (wantClock && isClockName(low)) { return &p; }
    if (!wantClock && isResetName(low) && !isClockName(low)) { return &p; }
  }
  return nullptr;
}

}  // namespace

QString inputNames(const TbDesign& design) {
  QStringList names;
  for (const TbPort& p : design.ports) {
    if (p.isInput()) { names << p.name; }
  }
  return names.isEmpty() ? QStringLiteral("(input 포트 없음)")
                         : names.join(", ");
}

Detected detectPorts(const TbDesign& design, const TbGenOptions& opt,
                     QString& error) {
  Detected d;
  bool byOverride = false;
  d.clock = choosePort(design, opt.clockOverride, true, byOverride);
  if (byOverride && (d.clock == nullptr || !d.clock->isInput())) {
    error = toolbox::formatError(
        toolbox::ErrorTarget::Settings, "클럭 이름",
        QString("클럭 포트 '%1'이(가) input 포트에 없습니다.")
            .arg(opt.clockOverride.trimmed()),
        QString("사용 가능한 input 포트: %1").arg(inputNames(design)));
    return d;
  }
  d.reset = choosePort(design, opt.resetOverride, false, byOverride);
  if (byOverride && (d.reset == nullptr || !d.reset->isInput())) {
    error = toolbox::formatError(
        toolbox::ErrorTarget::Settings, "리셋 이름",
        QString("리셋 포트 '%1'이(가) input 포트에 없습니다.")
            .arg(opt.resetOverride.trimmed()),
        QString("사용 가능한 input 포트: %1").arg(inputNames(design)));
    return d;
  }
  if (d.reset != nullptr) {
    const QString low = d.reset->name.toLower();
    d.resetActiveLow = opt.polarityOverride ? opt.resetActiveLow
                                            : autoActiveLow(low);
  }
  return d;
}

}  // namespace gen
}  // namespace tb
