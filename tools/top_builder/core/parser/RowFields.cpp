#include "parser/RowInternal.h"
#include "parser/TokenRules.h"
#include "parser/VerilogKeywords.h"

namespace top {
namespace rowdetail {

bool checkDirection(InputRow& row, const QString& file,
                    QVector<SourceError>& errors) {
  const QString raw = row.direction;
  const QString d = raw.toLower();
  row.direction = d;
  if (d == "input" || d == "output") { return true; }
  if (d == "inout") {
    addRowError(errors, file, row.excelRow, "A",
                "inout 방향은 지원하지 않습니다.",
                "input 또는 output만 지원합니다. inout 포트는 방향을 나눠 적으세요.");
    return false;
  }
  addRowError(errors, file, row.excelRow, "A",
              QString("방향 값 '%1'을(를) 알 수 없습니다.").arg(raw),
              "Direction 열에 input 또는 output을 적으세요.");
  return false;
}

bool checkBitDepth(InputRow& row, const QString& file,
                   QVector<SourceError>& errors) {
  if (row.bitDepth.isEmpty()) {
    addRowError(errors, file, row.excelRow, "B", "Bit Depth가 비어 있습니다.",
                "비트 수(예: 8) 또는 파라미터 폭 식(예: WIDTH)을 적으세요.");
    return false;
  }
  if (bitDepthSyntaxOk(row.bitDepth)) { return true; }
  addRowError(errors, file, row.excelRow, "B",
              QString("Bit Depth '%1'을(를) 해석할 수 없습니다.")
                  .arg(row.bitDepth),
              "1 이상의 정수 또는 영문·숫자·+-*/()·공백만 쓰는 폭 식을 적으세요.");
  return false;
}

bool checkSignal(InputRow& row, const QString& file,
                 QVector<SourceError>& errors) {
  if (row.signal.isEmpty()) {
    addRowError(errors, file, row.excelRow, "C", "Signal Name이 비어 있습니다.",
                "서브모듈 포트 이름을 Signal Name 열에 적으세요.");
    return false;
  }
  if (isVerilogIdentifier(row.signal)) { return true; }
  addRowError(errors, file, row.excelRow, "C",
              QString("Signal Name '%1'이(가) 올바른 Verilog 식별자가 "
                      "아닙니다.").arg(row.signal),
              "영문/숫자/_/$만 쓰고 숫자로 시작하지 않게, 키워드는 피하세요.");
  return false;
}

}  // namespace rowdetail
}  // namespace top
