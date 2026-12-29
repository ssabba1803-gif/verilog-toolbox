#include "validator/ConcatInternal.h"
#include "parser/NetSlice.h"
#include "parser/TokenRules.h"

namespace top {
namespace concatdetail {

bool checkConstItem(const QString& file, const InputRow& row,
                    const ConcatRow& c, QVector<SourceError>& errors) {
  if (row.direction == "output") {
    addConcatError(errors, file, c.excelRow, "F",
        QString("output 포트 '%1'의 연접에 상수 항목(%2)은 쓸 수 없습니다.")
            .arg(row.signal, c.topNet),
        "output 연접은 네트 항목만 두거나 포트 연결을 나눠 적으세요.");
    return false;
  }
  if (!isConstLiteral(c.topNet)) {
    addConcatError(errors, file, c.excelRow, "C",
        QString("연접 분해 시트 %1행: 상수 항목 '%2'이(가) 상수 "
                "리터럴이 아닙니다.").arg(c.excelRow).arg(c.topNet),
        "13'd0처럼 폭을 가진 상수 리터럴로 적으세요.");
    return false;
  }
  return true;
}

void checkPortConcat(const ModuleSource& m, const InputRow& row,
                     QVector<SourceError>& errors) {
  QVector<const ConcatRow*> items;
  for (const ConcatRow& c : m.concatRows) {
    if (c.port == row.signal) { items.append(&c); }
  }
  if (items.isEmpty()) {
    addConcatError(errors, m.fileName, row.excelRow, "D",
        QString("Top Type이 concat인 포트 '%1'의 '연접 분해' 시트 행이 "
                "없습니다.").arg(row.signal),
        "Port Extractor로 다시 추출하거나 '연접 분해' 시트에 이 포트 "
        "행을 추가하세요.");
    return;
  }
  for (const ConcatRow* c : items) {
    if (!concatRowUndecomposable(*c)) { continue; }
    addConcatError(errors, m.fileName, c->excelRow, "B",
        QString("연접 분해 시트 %1행: 포트 '%2'는 분해 불가 항목이 있어 "
                "연접을 생성할 수 없습니다.").arg(c->excelRow).arg(row.signal),
        "Port Extractor에서 다시 추출하거나 이 항목을 분해할 수 있게 Top "
        "코드를 고친 뒤 '연접 분해' 시트를 갱신하세요.");
    return;
  }
  int pw = 0;
  const bool pwOk =
      smallIntValue(row.bitDepth.trimmed(), kMaxPortWidth, pw) && pw >= 1;
  if (!pwOk) {
    addConcatError(errors, m.fileName, row.excelRow, "B",
        QString("연접 연결 포트 '%1'의 Bit Depth '%2'을(를) 정수로 읽을 수 "
                "없습니다.").arg(row.signal, row.bitDepth),
        "연접 연결 포트는 Bit Depth를 정수(예: 16)로 적으세요.");
    return;
  }
  int sum = 0;
  bool allOk = true;
  for (const ConcatRow* c : items) {
    int w = 0;
    if (!checkItem(m, row, *c, w, errors)) {
      allOk = false;
      continue;
    }
    sum += w;
  }
  if (allOk && sum != pw) {
    addConcatError(errors, m.fileName, row.excelRow, "D",
        QString("포트 '%1' %2비트 vs 연접 %3비트 불일치.")
            .arg(row.signal).arg(pw).arg(sum),
        "연접 분해 시트의 Port Bits 합을 포트 폭에 맞추세요.");
  }
}

}  // namespace concatdetail
}  // namespace top
