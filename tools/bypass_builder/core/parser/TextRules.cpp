#include "parser/TextRules.h"
#include <QRegularExpression>
#include <QSet>
#include "parser/WidthEval.h"

namespace bypass {
namespace {

const QSet<QString>& keywords() {
  static const QSet<QString> set = [] {
    const QString all = QStringLiteral(
        "always and assign automatic begin buf bufif0 bufif1 case casex "
        "casez cell cmos config deassign default defparam design disable "
        "edge else end endcase endconfig endfunction endgenerate endmodule "
        "endprimitive endspecify endtable endtask event for force forever "
        "fork function generate genvar highz0 highz1 if ifnone incdir "
        "include initial inout input instance integer join large liblist "
        "library localparam macromodule medium module nand negedge nmos nor "
        "noshowcancelled not notif0 notif1 or output parameter pmos posedge "
        "primitive pull0 pull1 pulldown pullup pulsestyle_onevent "
        "pulsestyle_ondetect rcmos real realtime reg release repeat rnmos "
        "rpmos rtran rtranif0 rtranif1 scalared showcancelled signed small "
        "specify specparam strong0 strong1 supply0 supply1 table task time "
        "tran tranif0 tranif1 tri tri0 tri1 triand trior trireg unsigned "
        "use uwire vectored wait wand weak0 weak1 while wire wor xnor xor");
    QSet<QString> result;
    for (const QString& word : all.split(QLatin1Char(' '),
                                         Qt::SkipEmptyParts)) {
      result.insert(word);
    }
    return result;
  }();
  return set;
}

bool namesOk(const QStringList& names) {
  for (const QString& name : names) {
    if (name == QLatin1String("$clog2")) { continue; }
    if (isKeyword(name)) { return false; }
    if (!isIdentifier(name)) { return false; }
  }
  return true;
}

}  // namespace

bool isKeyword(const QString& word) { return keywords().contains(word); }

bool isIdentifier(const QString& word) {
  static const QRegularExpression re(
      QStringLiteral("^[A-Za-z_][A-Za-z0-9_$]*$"));
  return re.match(word).hasMatch() && !isKeyword(word);
}

bool isAllDigits(const QString& s) {
  if (s.isEmpty()) { return false; }
  for (const QChar c : s) {
    if (c < QLatin1Char('0') || c > QLatin1Char('9')) { return false; }
  }
  return true;
}

QStringList identifiersIn(const QString& expr) {
  static const QRegularExpression re(
      QStringLiteral("(?<![A-Za-z0-9_$])([A-Za-z_$][A-Za-z0-9_$]*)"));
  QStringList out;
  auto it = re.globalMatch(expr);
  while (it.hasNext()) {
    const QString name = it.next().captured(1);
    if (name == QLatin1String("$clog2") || isKeyword(name)) { continue; }
    if (!out.contains(name)) { out.append(name); }
  }
  return out;
}
QString indentBlock(const QString& text, const QString& prefix) {
  QStringList out;
  for (const QString& line : text.split(QLatin1Char('\n'))) {
    const QString t = line.trimmed();
    if (!t.isEmpty()) { out << prefix + t; }
  }
  return out.join(QLatin1Char('\n'));
}

bool bitDepthExprOk(const QString& expr) {
  const WidthValue v = evalWidthExpr(expr, {});
  if (!v.syntaxOk) { return false; }
  return v.constant ? (v.value >= 1 && v.value <= 65536)
                    : namesOk(identifiersIn(expr));
}
}  // namespace bypass
