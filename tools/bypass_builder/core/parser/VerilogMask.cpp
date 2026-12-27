#include "parser/VerilogHeader.h"

namespace bypass {
namespace {

int maskLine(QString& out, const QString& src, int i) {
  const int n = static_cast<int>(src.size());
  while (i < n && src.at(i) != QLatin1Char('\n')) {
    out[i] = QLatin1Char(' ');
    ++i;
  }
  return i;
}

int maskBlock(QString& out, const QString& src, int start) {
  const int n = static_cast<int>(src.size());
  if (start + 1 < n) {
    out[start] = QLatin1Char(' ');
    out[start + 1] = QLatin1Char(' ');
  }
  int i = start + 2;
  while (i < n) {
    const bool end = src.at(i) == QLatin1Char('*') && i + 1 < n &&
                     src.at(i + 1) == QLatin1Char('/');
    if (end) {
      out[i] = QLatin1Char(' ');
      out[i + 1] = QLatin1Char(' ');
      return i + 2;
    }
    if (src.at(i) != QLatin1Char('\n')) { out[i] = QLatin1Char(' '); }
    ++i;
  }
  return i;
}

int maskString(QString& out, const QString& src, int start) {
  const int n = static_cast<int>(src.size());
  out[start] = QLatin1Char(' ');
  int i = start + 1;
  while (i < n) {
    if (src.at(i) == QLatin1Char('"')) {
      out[i] = QLatin1Char(' ');
      return i + 1;
    }
    if (src.at(i) != QLatin1Char('\n')) { out[i] = QLatin1Char(' '); }
    ++i;
  }
  return i;
}

}  // namespace

QString maskVerilog(const QString& source) {
  QString out = source;
  const int n = static_cast<int>(source.size());
  int i = 0;
  while (i < n) {
    const QChar c = source.at(i);
    const bool slash = c == QLatin1Char('/') && i + 1 < n;
    if (slash && source.at(i + 1) == QLatin1Char('/')) {
      i = maskLine(out, source, i);
      continue;
    }
    if (slash && source.at(i + 1) == QLatin1Char('*')) {
      i = maskBlock(out, source, i);
      continue;
    }
    if (c == QLatin1Char('"')) {
      i = maskString(out, source, i);
      continue;
    }
    ++i;
  }
  return out;
}

}  // namespace bypass
