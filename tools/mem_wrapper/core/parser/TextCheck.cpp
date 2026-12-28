#include "parser/TextCheck.h"
#include <QByteArray>
#include <cstddef>
#include <string_view>
#include "ReservedKeywords.h"

namespace mem {

bool isKeyword(const QString& word) {
  const QByteArray utf8 = word.toUtf8();
  return toolbox::isMemReservedKeyword(
      std::string_view(utf8.constData(), static_cast<size_t>(utf8.size())));
}

bool isIdentifier(const QString& word) {
  if (word.isEmpty() || isKeyword(word)) { return false; }
  for (int i = 0; i < word.size(); ++i) {
    const QChar c = word.at(i);
    const bool letter = (c >= QLatin1Char('A') && c <= QLatin1Char('Z')) ||
        (c >= QLatin1Char('a') && c <= QLatin1Char('z'));
    const bool digit = c >= QLatin1Char('0') && c <= QLatin1Char('9');
    if (i == 0 && !letter && c != QLatin1Char('_')) { return false; }
    const bool badRest = !letter && !digit && c != QLatin1Char('_') &&
                         c != QLatin1Char('$');
    if (i > 0 && badRest) { return false; }
  }
  return true;
}

bool isAllDigits(const QString& s) {
  if (s.isEmpty()) { return false; }
  for (const QChar c : s) {
    if (c < QLatin1Char('0') || c > QLatin1Char('9')) { return false; }
  }
  return true;
}

QStringList splitTokens(const QString& s) {
  QStringList out;
  QString cur;
  for (const QChar c : s) {
    const bool sep = c == QLatin1Char(',') || c == QLatin1Char(';') ||
                     c.isSpace();
    if (sep && !cur.isEmpty()) { out << cur; cur.clear(); continue; }
    if (sep) { cur.clear(); continue; }
    cur += c;
  }
  if (!cur.isEmpty()) { out << cur; }
  return out;
}

QString normalizeKey(const QString& s) {
  return s.simplified().toLower();
}

}  // namespace mem
