#pragma once
#include <QString>
#include <QStringList>

namespace top {
namespace namepattern {

inline void flushToken(QString& cur, QStringList& out) {
  if (cur.isEmpty()) { return; }
  out << cur;
  cur.clear();
}

// '_'와 camelCase 경계로 이름을 토큰으로 나눠 소문자로 돌려준다.
inline QStringList splitTokens(const QString& name) {
  QStringList out;
  QString cur;
  for (int i = 0; i < name.size(); ++i) {
    const QChar c = name.at(i);
    if (!c.isLetterOrNumber()) { flushToken(cur, out); continue; }
    const bool boundary = i > 0 && name.at(i - 1).isLower() && c.isUpper();
    if (boundary) { flushToken(cur, out); }
    cur += c;
  }
  flushToken(cur, out);
  for (QString& t : out) { t = t.toLower(); }
  return out;
}

inline bool isEnableToken(const QString& t) {
  static const QStringList kEnable = {
      QStringLiteral("en"), QStringLiteral("ena"), QStringLiteral("enable"),
      QStringLiteral("cken"), QStringLiteral("clken"),
      QStringLiteral("clkena"), QStringLiteral("clocken"),
      QStringLiteral("clockena"), QStringLiteral("clockenable")};
  return kEnable.contains(t);
}

inline bool isClockToken(const QString& t) {
  return t.contains(QLatin1String("clk")) ||
         t.contains(QLatin1String("clock"));
}

// rst/reset 계열 토큰. burst·first 처럼 중간에 rst가 든 단어는 제외한다.
inline bool isResetToken(const QString& t) {
  if (t == QLatin1String("rst") || t == QLatin1String("reset") ||
      t == QLatin1String("nrst") || t == QLatin1String("arst")) {
    return true;
  }
  return t.startsWith(QLatin1String("rst")) ||
         t.startsWith(QLatin1String("nrst")) ||
         t.startsWith(QLatin1String("arst")) ||
         t.startsWith(QLatin1String("srst")) ||
         t.startsWith(QLatin1String("xrst")) ||
         t.startsWith(QLatin1String("reset")) ||
         t.endsWith(QLatin1String("reset")) ||
         t.endsWith(QLatin1String("resetn"));
}

}  // namespace namepattern

// 이름 패턴 기반 판별(합성·정밀 CDC 검사가 아니다). clk_en 같은 인에이블은
// 클럭으로 보지 않고, burst 같이 중간에 rst가 있는 단어는 리셋이 아니다.
inline bool hasClockResetToken(const QString& name, bool clockKind) {
  bool hit = false;
  bool enable = false;
  for (const QString& t : namepattern::splitTokens(name)) {
    const bool tok = clockKind ? namepattern::isClockToken(t)
                               : namepattern::isResetToken(t);
    hit = hit || tok;
    enable = enable || namepattern::isEnableToken(t);
  }
  return hit && !enable;
}

inline bool isClockName(const QString& name) {
  return hasClockResetToken(name, true);
}

inline bool isResetName(const QString& name) {
  return hasClockResetToken(name, false);
}

inline bool isClockResetName(const QString& name) {
  return isClockName(name) || isResetName(name);
}

}  // namespace top
