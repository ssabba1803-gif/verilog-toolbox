#include "parser/InitInternal.h"
#include <QRegularExpression>

namespace mem {
namespace initdetail {
namespace {
void markTooMany(bool* tooMany) {
  if (tooMany != nullptr) { *tooMany = true; }
}
}  // namespace

bool isHexDigits(const QString& t) {
  if (t.isEmpty()) { return false; }
  for (const QChar c : t) {
    const bool hex = (c >= QLatin1Char('0') && c <= QLatin1Char('9')) ||
        (c >= QLatin1Char('A') && c <= QLatin1Char('F')) ||
        (c >= QLatin1Char('a') && c <= QLatin1Char('f'));
    if (!hex) { return false; }
  }
  return true;
}

QStringList hexTokens(const QString& body, bool& ok, int maxWords,
                      bool* tooMany) {
  QStringList out;
  ok = true;
  if (tooMany != nullptr) { *tooMany = false; }
  QString cleaned = body;
  cleaned.replace(QLatin1Char(','), QLatin1Char(' '));
  for (QString t : cleaned.split(QRegularExpression("\\s+"),
                                 Qt::SkipEmptyParts)) {
    t.remove(QLatin1Char('_'));
    if (t.isEmpty()) { continue; }
    if (!isHexDigits(t)) { ok = false; return QStringList{t}; }
    out << t;
    const bool over = maxWords > 0 && out.size() > maxWords;
    if (over) {
      markTooMany(tooMany);
      return out;
    }
  }
  return out;
}

QString stripLineComments(const QString& text) {
  QStringList kept;
  for (const QString& line : text.split(QLatin1Char('\n'))) {
    QString ln = line;
    const int p = ln.indexOf(QLatin1String("//"));
    if (p >= 0) { ln = ln.left(p); }
    ln = ln.trimmed();
    if (ln.startsWith(QLatin1Char(';'))) { continue; }
    kept << ln;
  }
  return kept.join(QLatin1Char('\n'));
}

bool readRadix(const QString& text, QString& cause, QString& action) {
  const int at = text.indexOf(QLatin1String("memory_initialization_radix"),
                              0, Qt::CaseInsensitive);
  if (at < 0) {
    cause = ".coe에 memory_initialization_radix 줄이 없습니다.";
    action = "Xilinx .coe 형식(radix=16)으로 다시 저장하세요.";
    return false;
  }
  const int eq = text.indexOf(QLatin1Char('='), at);
  QString digits;
  int i = eq + 1;
  while (eq >= 0 && i < text.size() && text.at(i).isSpace()) { ++i; }
  for (; eq >= 0 && i < text.size(); ++i) {
    if (!text.at(i).isDigit()) { break; }
    digits += text.at(i);
  }
  if (digits.toInt() != 16) {
    cause = QString(".coe의 memory_initialization_radix가 16이 아닙니다"
                    "(현재 '%1').").arg(digits.isEmpty() ? "없음" : digits);
    action = "memory_initialization_radix=16; 인 .coe만 지원합니다.";
    return false;
  }
  return true;
}

}  // namespace initdetail
}  // namespace mem
