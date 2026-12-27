#include "parser/VerilogHeader.h"
#include <QRegularExpression>
#include "parser/PortSyntax.h"

namespace bypass {
namespace {

// 한 선언문(input [7:0] a, b;)에서 name의 ANSI 선언 줄을 만든다.
QString declFromStatement(const QString& maskedStmt,
                          const QString& rawStmt, const QString& name) {
  static const QRegularExpression headRe(QStringLiteral(
      "^\\s*(input|output|inout)\\b\\s*"
      "(?:(?:wire|reg|tri|signed)\\s+)*(?:\\[[^\\]]*\\]\\s*)?"));
  const int comma = maskedStmt.indexOf(QLatin1Char(','));
  const QString firstMasked = comma < 0 ? maskedStmt
                                        : maskedStmt.left(comma);
  const QString firstRaw = comma < 0 ? rawStmt : rawStmt.left(comma);
  const QRegularExpressionMatch hm = headRe.match(firstMasked);
  if (!hm.hasMatch()) { return QString(); }
  const int headLen = static_cast<int>(hm.capturedLength());
  const QString head = firstRaw.left(headLen).trimmed();
  QStringList rest;
  rest << maskedStmt.mid(headLen);
  if (comma >= 0) {
    const QStringList more = maskedStmt.mid(comma + 1).split(',');
    for (const QString& s : more) { rest << s; }
  }
  for (const QString& seg : rest) {
    if (seg.trimmed() == name) { return head + " " + name; }
  }
  return QString();
}

QString findPortDecl(const QString& mb, const QString& rb,
                     const BypassPort& port) {
  static const QRegularExpression stmtRe(
      QStringLiteral("\\b(input|output|inout)\\b[^;]*;"));
  auto it = stmtRe.globalMatch(mb);
  while (it.hasNext()) {
    const QRegularExpressionMatch m = it.next();
    QString maskedStmt = m.captured(0);
    QString rawStmt = rb.mid(m.capturedStart(), m.capturedLength());
    if (maskedStmt.endsWith(QLatin1Char(';'))) { maskedStmt.chop(1); }
    if (rawStmt.endsWith(QLatin1Char(';'))) { rawStmt.chop(1); }
    const QString decl = declFromStatement(maskedStmt, rawStmt, port.signal);
    if (!decl.isEmpty()) { return decl; }
  }
  return portDeclText(port);
}

}  // namespace

bool buildLegacyPortList(const QString& masked, const QString& raw,
                         int bodyStart, const QVector<BypassPort>& ports,
                         QString& portText, QString& error) {
  const int semi = masked.indexOf(QLatin1Char(';'), bodyStart);
  if (semi < 0) {
    error = "모듈 헤더 끝의 ';'를 찾지 못했습니다.";
    return false;
  }
  int bodyEnd = masked.indexOf(QLatin1Char('\n'), semi);
  static const QRegularExpression endRe(QStringLiteral("\\bendmodule\\b"));
  const QRegularExpressionMatch em = endRe.match(masked, semi);
  if (em.hasMatch()) { bodyEnd = static_cast<int>(em.capturedStart()); }
  if (bodyEnd < 0) { bodyEnd = static_cast<int>(masked.size()); }
  const QString mb = masked.mid(semi + 1, bodyEnd - semi - 1);
  const QString rb = raw.mid(semi + 1, bodyEnd - semi - 1);
  if (ports.isEmpty()) {
    error = "모듈에 포트가 없습니다.";
    return false;
  }
  QStringList lines;
  for (const BypassPort& p : ports) {
    lines << "  " + findPortDecl(mb, rb, p);
  }
  portText = lines.join(QStringLiteral(",\n"));
  return true;
}

}  // namespace bypass
