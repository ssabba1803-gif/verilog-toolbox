#include "parser/StubPort.h"
#include <QRegularExpression>
#include "parser/StubScan.h"
#include "parser/StubText.h"
#include "parser/StubWidth.h"

namespace stub {
namespace {

struct AnsiState {
  Dir dir = Dir::Input;
  bool dirSet = false;
  bool isReg = false;
  bool isSigned = false;
  QString range;
};

Dir toDir(const QString& w) {
  if (w == QLatin1String("output")) { return Dir::Output; }
  if (w == QLatin1String("inout")) { return Dir::Inout; }
  return Dir::Input;
}

bool isTypeKw(const QString& t) {
  return t == QLatin1String("wire") || t == QLatin1String("tri") ||
         t == QLatin1String("var") || t == QLatin1String("logic") ||
         t == QLatin1String("bit") || t == QLatin1String("signed") ||
         t == QLatin1String("unsigned") || t == QLatin1String("reg");
}

bool parseAnsiChunk(const QString& raw, const QHash<QString, int>& params,
                    AnsiState& st, Port& out) {
  const QString s = squeeze(raw);
  if (s.isEmpty()) { return false; }
  const QStringList toks = s.split(QLatin1Char(' '), Qt::SkipEmptyParts);
  int idx = 0;
  const QString t0 = toks.value(0);
  const bool hasDir = t0 == QLatin1String("input") ||
                      t0 == QLatin1String("output") ||
                      t0 == QLatin1String("inout");
  if (hasDir) {
    st.dir = toDir(t0);
    st.dirSet = true;
    st.isReg = false;
    st.isSigned = false;
    st.range.clear();
    idx = 1;
  }
  if (!st.dirSet) { return false; }
  while (idx < toks.size() && isTypeKw(toks.at(idx))) {
    st.isReg = st.isReg || toks.at(idx) == QLatin1String("reg");
    st.isSigned = st.isSigned || toks.at(idx) == QLatin1String("signed");
    idx += 1;
  }
  QString rest;
  for (int i = idx; i < toks.size(); ++i) {
    if (!rest.isEmpty()) { rest += QLatin1Char(' '); }
    rest += toks.at(i);
  }
  if (rest.isEmpty()) { return false; }
  if (rest.startsWith(QLatin1Char('['))) {
    QString tail;
    const QString range = takeRangePrefix(rest, tail);
    rest = tail;
    st.range = range.isEmpty() ? st.range : range;
  }
  const QString name = firstIdent(rest);
  if (name.isEmpty()) { return false; }
  out = Port();
  out.name = name;
  out.dir = st.dir;
  out.isReg = st.isReg;
  out.isSigned = st.isSigned;
  resolveRange(st.range, params, out);
  return true;
}

void parseDeclChunk(const QString& dirWord, QString rest,
                    const QHash<QString, int>& params, QVector<Port>& out) {
  rest = squeeze(rest);
  bool isReg = false;
  bool isSigned = false;
  const QStringList parts = rest.split(QLatin1Char(' '), Qt::SkipEmptyParts);
  int idx = 0;
  const bool firstRange = rest.startsWith(QLatin1Char('['));
  if (!firstRange) {
    while (idx < parts.size() && isTypeKw(parts.at(idx))) {
      isReg = isReg || parts.at(idx) == QLatin1String("reg");
      isSigned = isSigned || parts.at(idx) == QLatin1String("signed");
      idx += 1;
    }
  }
  QString remain;
  for (int i = idx; i < parts.size(); ++i) {
    if (!remain.isEmpty()) { remain += QLatin1Char(' '); }
    remain += parts.at(i);
  }
  QString afterRange;
  const QString range = takeRangePrefix(remain, afterRange);
  remain = afterRange;
  const Dir dir = toDir(dirWord);
  for (const QString& chunk : splitTopLevel(remain, QLatin1Char(','))) {
    const QString name = firstIdent(chunk.trimmed());
    if (name.isEmpty()) { continue; }
    Port p;
    p.name = name;
    p.dir = dir;
    p.isReg = isReg;
    p.isSigned = isSigned;
    resolveRange(range, params, p);
    out << p;
  }
}

}  // namespace

void parseAnsiPorts(const QString& content,
                    const QHash<QString, int>& params,
                    QVector<Port>& ports) {
  AnsiState st;
  for (const QString& chunk : splitTopLevel(content, QLatin1Char(','))) {
    Port p;
    if (parseAnsiChunk(chunk, params, st, p)) { ports << p; }
  }
}

QHash<QString, Port> parseBodyPorts(const QString& body,
                                    const QHash<QString, int>& params) {
  QHash<QString, Port> decls;
  static const QRegularExpression re(QStringLiteral(
      "(?:^|[;\\n])\\s*(input|output|inout)\\b([^;]*);"));
  auto it = re.globalMatch(body);
  while (it.hasNext()) {
    const QRegularExpressionMatch m = it.next();
    QVector<Port> list;
    parseDeclChunk(m.captured(1), m.captured(2), params, list);
    for (const Port& p : list) { decls.insert(p.name, p); }
  }
  return decls;
}

}  // namespace stub
