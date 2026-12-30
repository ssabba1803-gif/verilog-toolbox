#include "classify/StubClassify.h"
#include <QStringList>

namespace stub {
namespace {

QString stripIoMarks(QString low) {
  if (low.startsWith(QStringLiteral("in_"))) { low = low.mid(3); }
  else if (low.startsWith(QStringLiteral("i_"))) { low = low.mid(2); }
  if (low.endsWith(QStringLiteral("_in"))) { low.chop(3); }
  else if (low.endsWith(QStringLiteral("_i"))) { low.chop(2); }
  return low;
}

int clockScore(const QString& name) {
  const QString low = stripIoMarks(name.toLower());
  if (low == QLatin1String("clk") || low == QLatin1String("clock")) {
    return 0;
  }
  static const QStringList named = {"pclk", "aclk", "hclk", "mclk",
                                    "sclk", "vclk", "dclk", "bclk"};
  if (named.contains(low)) { return 1; }
  if (low.endsWith(QStringLiteral("clk")) ||
      low.endsWith(QStringLiteral("clock"))) {
    return 2;
  }
  return -1;
}

int resetScore(const QString& name) {
  const QString low = stripIoMarks(name.toLower());
  static const QStringList exact = {
      "rst", "rstn", "rst_n", "reset", "resetn", "reset_n", "presetn",
      "preset_n", "aresetn", "arst", "arstn", "arst_n", "srst", "srstn",
      "srst_n", "nrst"};
  if (exact.contains(low)) { return 0; }
  if (low.contains(QStringLiteral("rst")) ||
      low.contains(QStringLiteral("reset"))) {
    return 1;
  }
  return -1;
}

}  // namespace

int clockScoreOf(const QString& name) { return clockScore(name); }
int resetScoreOf(const QString& name) { return resetScore(name); }

QString detectClock(const QVector<Port>& ports) {
  QString best;
  int bestScore = 99;
  for (const Port& p : ports) {
    if (p.dir != Dir::Input) { continue; }
    const int s = clockScore(p.name);
    if (s < 0 || s >= bestScore) { continue; }
    best = p.name;
    bestScore = s;
  }
  return best;
}

QString detectReset(const QVector<Port>& ports, bool* activeLow) {
  QString best;
  int bestScore = 99;
  for (const Port& p : ports) {
    if (p.dir != Dir::Input) { continue; }
    const int s = resetScore(p.name);
    if (s < 0 || s >= bestScore) { continue; }
    best = p.name;
    bestScore = s;
  }
  if (activeLow != nullptr) { *activeLow = resetLooksActiveLow(best); }
  return best;
}

bool resetLooksActiveLow(const QString& name) {
  const QString low = name.toLower();
  if (low.isEmpty()) { return true; }
  if (low.startsWith(QStringLiteral("nrst"))) { return true; }
  return low.endsWith(QLatin1Char('n'));
}

bool isApbDesign(const QVector<Port>& ports) {
  for (const Port& p : ports) {
    const QString u = p.name.toUpper();
    const bool hit = u.contains("PSEL") || u.contains("PENABLE") ||
                     u.contains("PWRITE") || u.contains("PREADY") ||
                     u.contains("PRDATA") || u.contains("PSLVERR");
    if (hit) { return true; }
  }
  return false;
}

bool isApbPreadyName(const QString& name) {
  return name.toUpper().contains(QStringLiteral("PREADY"));
}

bool isApbPrdataName(const QString& name) {
  return name.toUpper().contains(QStringLiteral("PRDATA"));
}

bool isApbPslverrName(const QString& name) {
  return name.toUpper().contains(QStringLiteral("PSLVERR"));
}

}  // namespace stub
