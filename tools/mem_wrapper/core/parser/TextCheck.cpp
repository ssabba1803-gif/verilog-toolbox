#include "parser/TextCheck.h"

namespace mem {

bool isKeyword(const QString& word) {
  static const QStringList kWords = QStringLiteral(
      "always and assign automatic begin buf bufif0 bufif1 case casex casez "
      "cell cmos config deassign default defparam design disable edge else "
      "end endcase endconfig endfunction endgenerate endmodule endprimitive "
      "endspecify endtable endtask event for force forever fork function "
      "generate genvar highz0 highz1 if ifnone incdir include initial inout "
      "input instance integer join large liblist library localparam "
      "macromodule medium module nand negedge nmos nor noshowcancelled not "
      "notif0 or output parameter pmos posedge primitive pull0 pull1 "
      "pulldown pullup "
      "pulsestyle_onevent pulsestyle_ondetect rcmos real realtime reg release "
      "repeat rnmos rpmos rtran rtranif0 rtranif1 scalared showcancelled "
      "signed small specify specparam strong0 strong1 supply0 supply1 table "
      "task time tran tranif0 tranif1 tri tri0 tri1 triand trior trireg "
      "unsigned use vectored wait wand weak0 weak1 while wire wor xnor xor")
      .split(' ');
  return kWords.contains(word);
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
