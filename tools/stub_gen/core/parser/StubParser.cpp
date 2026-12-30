#include "parser/StubParser.h"
#include <QHash>
#include <QRegularExpression>
#include "parser/StubPort.h"
#include "parser/StubScan.h"
#include "parser/StubText.h"
#include "parser/StubWidth.h"

namespace stub {
namespace {

int skipWs(const QString& s, int pos) {
  int p = pos;
  while (p < s.size() && s.at(p).isSpace()) { p += 1; }
  return p;
}

bool fail(StubDesign& out, const QString& msg) {
  out.ok = false;
  out.error = msg;
  return false;
}

bool takeParamList(const QString& masked, int& pos,
                   QHash<QString, int>& params, StubDesign& out) {
  const int p = skipWs(masked, pos + 1);
  const bool parenOk = p < masked.size() && masked.at(p) == QLatin1Char('(');
  if (!parenOk) { return fail(out, QStringLiteral("#(...) 가 없습니다.")); }
  const int closeP = findMatchParen(masked, p);
  if (closeP < 0) {
    return fail(out, QStringLiteral("파라미터 괄호가 닫히지 않았습니다."));
  }
  collectParams(masked.mid(p + 1, closeP - p - 1), params);
  pos = closeP + 1;
  return true;
}

void collectNonAnsi(const QString& portList, const QString& body,
                    const QHash<QString, int>& params,
                    QVector<Port>& ports) {
  const QHash<QString, Port> decls = parseBodyPorts(body, params);
  for (const QString& raw : splitTopLevel(portList, QLatin1Char(','))) {
    const QString name = firstIdent(squeeze(raw));
    if (name.isEmpty()) { continue; }
    Port p;
    p.name = name;
    p.dir = Dir::Input;
    const auto it = decls.constFind(name);
    if (it != decls.constEnd()) { p = it.value(); }
    ports << p;
  }
}

}  // namespace

bool parseModule(const QString& text, StubDesign& out) {
  out = StubDesign();
  const QString masked = maskComments(text);
  static const QRegularExpression modRe(
      QStringLiteral("\\bmodule\\s+([A-Za-z_][A-Za-z0-9_$]*)"));
  const QRegularExpressionMatch m = modRe.match(masked);
  if (!m.hasMatch()) {
    return fail(out, QStringLiteral("module 선언을 찾지 못했습니다."));
  }
  const int modPos = m.capturedStart();
  out.moduleName = m.captured(1);
  int pos = skipWs(masked, m.capturedEnd());
  QHash<QString, int> params;
  const bool hasParams = pos < masked.size() &&
                         masked.at(pos) == QLatin1Char('#');
  bool paramOk = true;
  if (hasParams) { paramOk = takeParamList(masked, pos, params, out); }
  if (!paramOk) { return false; }
  pos = skipWs(masked, pos);
  const bool portOpen = pos < masked.size() &&
                        masked.at(pos) == QLatin1Char('(');
  if (!portOpen) {
    return fail(out, QStringLiteral("포트 목록 (...) 이 없습니다."));
  }
  const int portClose = findMatchParen(masked, pos);
  if (portClose < 0) {
    return fail(out, QStringLiteral("포트 목록 괄호가 닫히지 않았습니다."));
  }
  const QString portList = masked.mid(pos + 1, portClose - pos - 1);
  const int semi = masked.indexOf(QLatin1Char(';'), portClose);
  if (semi < 0) {
    return fail(out, QStringLiteral("module 헤더 끝 ';' 가 없습니다."));
  }
  out.headerText = text.mid(modPos, semi - modPos + 1).trimmed();
  out.headerText.replace(QStringLiteral("\r\n"), QStringLiteral("\n"));
  out.headerText.replace(QLatin1Char('\r'), QLatin1Char('\n'));
  out.preamble = directivePreamble(text, modPos);
  int endMod = masked.indexOf(QStringLiteral("endmodule"), semi + 1);
  if (endMod < 0) { endMod = masked.size(); }
  const QString body = masked.mid(semi + 1, endMod - semi - 1);
  collectBodyDecls(body, params, out.extraDecls);
  static const QRegularExpression dirRe(
      QStringLiteral("\\b(input|output|inout)\\b"));
  const bool ansi = dirRe.match(portList).hasMatch();
  out.ansi = ansi;
  if (ansi) { parseAnsiPorts(portList, params, out.ports); }
  else { collectNonAnsi(portList, body, params, out.ports); }
  if (out.ports.isEmpty()) {
    return fail(out, QStringLiteral("포트 목록을 해석하지 못했습니다."));
  }
  out.ok = true;
  return true;
}

}  // namespace stub
