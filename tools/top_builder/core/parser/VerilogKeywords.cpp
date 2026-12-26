#include "parser/VerilogKeywords.h"
#include <QRegularExpression>
#include <QSet>

namespace top {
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
    const QStringList words = all.split(QLatin1Char(' '), Qt::SkipEmptyParts);
    QSet<QString> result;
    for (const QString& word : words) { result.insert(word); }
    return result;
  }();
  return set;
}
}  // namespace

bool isVerilogKeyword(const QString& word) {
  return keywords().contains(word);
}

bool isVerilogIdentifier(const QString& word) {
  static const QRegularExpression re(
      QStringLiteral("^[A-Za-z_][A-Za-z0-9_$]*$"));
  if (!re.match(word).hasMatch()) { return false; }
  return !isVerilogKeyword(word);
}

}  // namespace top
