#include "parser/InitFile.h"
#include <QFile>
#include <QFileInfo>
#include <QSaveFile>

namespace mem {
namespace {

QString stripZeros(const QString& w) {
  int i = 0;
  while (i < w.size() - 1 && w.at(i) == QLatin1Char('0')) { ++i; }
  return w.mid(i).toUpper();
}

int hexVal(QChar c) {
  const char ch = c.toUpper().toLatin1();
  if (ch >= '0' && ch <= '9') { return ch - '0'; }
  if (ch >= 'A' && ch <= 'F') { return ch - 'A' + 10; }
  return -1;
}

}  // namespace

int digitCountFor(int width) { return (width + 3) / 4; }

bool normalizeWords(QStringList& words, int width, QString& cause) {
  const int digits = digitCountFor(width);
  const int topBits = width % 4;
  const int maxTop = topBits == 0 ? 15 : (1 << topBits) - 1;
  for (int i = 0; i < words.size(); ++i) {
    const QString w = stripZeros(words.at(i));
    const bool tooLong = w.size() > digits ||
        (w.size() == digits && hexVal(w.at(0)) > maxTop);
    if (tooLong) {
      cause = QString("초기값 '%1'(%2번째)이(가) Width %3비트를 넘습니다.")
                  .arg(w).arg(i + 1).arg(width);
      return false;
    }
    words[i] = w.rightJustified(digits, QLatin1Char('0'));
  }
  return true;
}

QString formatHex(const QStringList& words) {
  return words.join(QLatin1Char('\n')) + QLatin1Char('\n');
}

QString formatCoe(const QStringList& words) {
  QStringList lines;
  lines << QStringLiteral("; Verilog Toolbox - Memory Wrapper Generator")
        << QStringLiteral("memory_initialization_radix=16;")
        << QStringLiteral("memory_initialization_vector=");
  const QString last = words.isEmpty() ? QString() : words.last();
  for (int i = 0; i < words.size(); i += 8) {
    QStringList chunk = words.mid(i, 8);
    const bool tail = chunk.last() == last && i + 8 >= words.size();
    if (tail) { chunk.last() += QLatin1Char(';'); }
    else { chunk.last() += QLatin1Char(','); }
    lines << chunk.join(QStringLiteral(", "));
  }
  return lines.join(QLatin1Char('\n')) + QLatin1Char('\n');
}

}  // namespace mem
