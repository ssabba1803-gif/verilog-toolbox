#include "types/StubTypes.h"

namespace stub {

QString modeKey(Mode m) {
  switch (m) {
    case Mode::Zero: return QStringLiteral("zero");
    case Mode::One: return QStringLiteral("one");
    case Mode::Ff1Clk: return QStringLiteral("ff");
    case Mode::Direct: return QStringLiteral("direct");
  }
  return QStringLiteral("zero");
}

Mode modeFromKey(const QString& key, bool* ok) {
  const QString k = key.trimmed().toLower();
  if (ok != nullptr) { *ok = true; }
  if (k == QLatin1String("zero") || k == QLatin1String("0")) {
    return Mode::Zero;
  }
  if (k == QLatin1String("one") || k == QLatin1String("1")) {
    return Mode::One;
  }
  if (k == QLatin1String("ff") || k == QLatin1String("ff1clk") ||
      k == QLatin1String("1clk")) {
    return Mode::Ff1Clk;
  }
  if (k == QLatin1String("direct")) { return Mode::Direct; }
  if (ok != nullptr) { *ok = false; }
  return Mode::Zero;
}

QString modeLabel(Mode m) {
  switch (m) {
    case Mode::Zero: return QStringLiteral("0 고정");
    case Mode::One: return QStringLiteral("1 고정");
    case Mode::Ff1Clk: return QStringLiteral("1-clk FF");
    case Mode::Direct: return QStringLiteral("직결");
  }
  return QStringLiteral("0 고정");
}

}  // namespace stub
