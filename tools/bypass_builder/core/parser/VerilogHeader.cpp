#include "parser/VerilogHeader.h"
#include <QRegularExpression>
#include "parser/TextRules.h"

namespace bypass {
namespace {

int skipWs(const QString& s, int i) {
  while (i < s.size() && s.at(i).isSpace()) { ++i; }
  return i;
}

int matchParen(const QString& masked, int open) {
  int depth = 0;
  for (int i = open; i < masked.size(); ++i) {
    const QChar c = masked.at(i);
    if (c == QLatin1Char('(')) { ++depth; }
    if (c == QLatin1Char(')')) { --depth; }
    if (c == QLatin1Char(')') && depth == 0) { return i; }
  }
  return -1;
}

bool findParenSpan(const QString& masked, int pos, int& open, int& close) {
  if (pos >= masked.size() || masked.at(pos) != QLatin1Char('(')) {
    return false;
  }
  open = pos;
  close = matchParen(masked, pos);
  return close > open;
}

bool readParamBlock(const QString& masked, const QString& source, int pos,
                    QString& paramText, int& next, QString& error) {
  int open = 0;
  int close = 0;
  if (!findParenSpan(masked, pos, open, close)) {
    error = "parameter 목록의 '('를 찾지 못했습니다.";
    return false;
  }
  paramText = indentBlock(source.mid(open + 1, close - open - 1), "");
  next = skipWs(masked, close + 1);
  return true;
}

}  // namespace

bool extractVerilogHeader(const QString& source, const QString& moduleName,
                          const QVector<BypassPort>& ports,
                          QString& paramText, QString& portText,
                          QString& error) {
  const QString masked = maskVerilog(source);
  const QRegularExpression re(QStringLiteral("\\bmodule\\s+%1\\b")
      .arg(QRegularExpression::escape(moduleName)));
  const QRegularExpressionMatch m = re.match(masked);
  if (!m.hasMatch()) {
    error = QString("module %1 선언을 찾지 못했습니다.").arg(moduleName);
    return false;
  }
  int pos = skipWs(masked, static_cast<int>(m.capturedEnd()));
  paramText.clear();
  const bool hasHash = pos < masked.size() &&
                       masked.at(pos) == QLatin1Char('#');
  pos = hasHash ? skipWs(masked, pos + 1) : pos;
  if (hasHash && !readParamBlock(masked, source, pos, paramText, pos,
                                 error)) {
    return false;
  }
  int open = 0;
  int close = 0;
  if (!findParenSpan(masked, pos, open, close)) {
    error = "모듈 헤더에서 포트 목록 '('를 찾지 못했습니다.";
    return false;
  }
  const QString rawPorts = source.mid(open + 1, close - open - 1);
  const QString maskedPorts = masked.mid(open + 1, close - open - 1);
  static const QRegularExpression dirRe(
      QStringLiteral("\\b(input|output|inout)\\b"));
  if (!dirRe.match(maskedPorts).hasMatch()) {
    return buildLegacyPortList(masked, source, close + 1, ports, portText,
                               error);
  }
  portText = indentBlock(rawPorts, "");
  if (portText.isEmpty()) {
    error = "포트 목록이 비어 있습니다.";
    return false;
  }
  return true;
}
}  // namespace bypass
