#include "validator/ConcatInternal.h"
#include "parser/NetSlice.h"
#include "parser/TokenRules.h"
#include "parser/VerilogKeywords.h"

namespace top {
namespace concatdetail {
bool parseBits(const QString& text, const QString& base, int& hi, int& lo) {
  const QString t = text.trimmed();
  if (!t.startsWith('[') || !t.endsWith(']')) { return false; }
  const NetTemplate tpl = parseNetTemplate(base + t);
  if (!tpl.ok || !tpl.sliced) { return false; }
  hi = tpl.hi;
  lo = tpl.lo;
  return true;
}

bool checkItem(const ModuleSource& m, const InputRow& row,
               const ConcatRow& c, int& w, QVector<SourceError>& errors) {
  const QString file = m.fileName;
  int ph = 0;
  int pl = 0;
  if (!parseBits(c.portBits, QStringLiteral("b"), ph, pl)) {
    addConcatError(errors, file, c.excelRow, "B",
        QString("연접 분해 시트 %1행: Port Bits '%2' 형식이 올바르지 "
                "않습니다.").arg(c.excelRow).arg(c.portBits),
        "Port Bits를 [15:8] 또는 [3]처럼 적으세요.");
    return false;
  }
  w = ph - pl + 1;
  const QString type = c.type.toLower();
  if (type == "const") {
    return checkConstItem(file, row, c, errors);
  }
  if (type != "wire" && type != "reg") {
    addConcatError(errors, file, c.excelRow, "F",
        QString("연접 분해 시트 %1행: Type '%2'은(는) wire/reg/const만 "
                "쓸 수 있습니다.").arg(c.excelRow).arg(c.type),
        "Type 열에 wire, reg, const 중 하나를 적으세요.");
    return false;
  }
  if (!isVerilogIdentifier(c.topNet)) {
    addConcatError(errors, file, c.excelRow, "C",
        QString("연접 분해 시트 %1행: Top Net '%2'이(가) 올바른 Verilog "
                "식별자가 아닙니다.").arg(c.excelRow).arg(c.topNet),
        "영문/숫자/_/$만 쓰고 숫자로 시작하지 않게 적으세요.");
    return false;
  }
  if (c.netBits.trimmed().isEmpty()) {
    addConcatError(errors, file, c.excelRow, "D",
        QString("연접 분해 시트 %1행: Net Bits가 비어 있습니다.")
            .arg(c.excelRow),
        "신호의 비트 범위(예: [7:0])를 적으세요.");
    return false;
  }
  int nh = 0;
  int nl = 0;
  if (!parseBits(c.netBits, c.topNet, nh, nl)) {
    addConcatError(errors, file, c.excelRow, "D",
        QString("연접 분해 시트 %1행: Net Bits '%2' 형식이 올바르지 "
                "않습니다.").arg(c.excelRow).arg(c.netBits),
        "Net Bits를 [7:0] 또는 [3]처럼 적으세요.");
    return false;
  }
  const int nw = nh - nl + 1;
  if (nw != w) {
    addConcatError(errors, file, c.excelRow, "D",
        QString("연접 분해 시트 %1행: 포트 비트 '%2' %3비트 vs 네트 비트 "
                "'%4' %5비트 불일치.")
            .arg(c.excelRow).arg(c.portBits).arg(w).arg(c.netBits).arg(nw),
        "한 항목의 Port Bits와 Net Bits 폭을 같게 맞추세요.");
    return false;
  }
  return true;
}

}  // namespace concatdetail
}  // namespace top
