#include "parser/RowCond.h"
#include "parser/RowInternal.h"
#include "parser/NetSlice.h"
#include "parser/TokenRules.h"
#include "parser/VerilogKeywords.h"

namespace top {
namespace rowdetail {
namespace {

bool isValidTopTypeText(const QString& t) {
  return t == "input" || t == "output" || t == "wire" || t == "reg";
}

bool checkNoPortBase(InputRow& row, const QString& file,
                     QVector<SourceError>& errors) {
  row.isBaseAbsent = true;
  if (isValidTopTypeText(row.topType)) { return true; }
  addRowError(errors, file, row.excelRow, "E",
              QString("Top Net Name이 NO_PORT인데 Top Type이 '%1'입니다.")
                  .arg(row.topType),
              "input/output/wire/reg 중 하나를 적으세요.");
  return false;
}

bool checkNcType(const InputRow& row, const QString& file,
                 QVector<SourceError>& errors) {
  const QString tt = row.topType;
  if (tt.isEmpty() || tt == "nc" || tt == "const") { return true; }
  addRowError(errors, file, row.excelRow, "E",
              QString("Top Net Name이 NC/상수(%1)인데 Top Type이 '%2'입니다.")
                  .arg(row.topNet, row.topType),
              "Top Type을 비워 두거나 nc / const를 적으세요.");
  return false;
}

bool checkTemplate(InputRow& row, const QString& file,
                   QVector<SourceError>& errors) {
  const NetTemplate tpl = parseNetTemplate(row.topNet);
  if (!tpl.ok) {
    addRowError(errors, file, row.excelRow, "D", tpl.error, tpl.action);
    return false;
  }
  row.netBase = tpl.base;
  row.sliced = tpl.sliced;
  row.sliceHi = tpl.hi;
  row.sliceLo = tpl.lo;
  row.hasIndexPlaceholder = tpl.hasIndexPlaceholder;
  return true;
}

}  // namespace

bool checkTopSide(InputRow& row, const QString& file,
                  QVector<SourceError>& errors) {
  if (row.topNet.isEmpty()) {
    addRowError(errors, file, row.excelRow, "D",
                "Top Net Name이 비어 있습니다.",
                "연결할 네트 이름을 적거나, 연결하지 않을 포트는 NC, "
                "상수는 1'b0 같은 리터럴을 적으세요.");
    return false;
  }
  row.topType = row.topType.toLower();
  if (isNoPortToken(row.topNet)) {
    return checkNoPortBase(row, file, errors);
  }
  if (isNcName(row.topNet)) {
    row.isNc = true;
    return checkNcType(row, file, errors);
  }
  if (isConstLiteral(row.topNet)) {
    row.isConst = true;
    return checkNcType(row, file, errors);
  }
  if (row.topType == "concat") {
    row.isConcat = true;
    return true;
  }
  if (!checkTemplate(row, file, errors)) { return false; }
  if (row.topType.isEmpty()) {
    addRowError(errors, file, row.excelRow, "E",
                "Top Type이 비어 있습니다.",
                "input/output/wire/reg/concat 중 하나를 적으세요"
                "(NC·상수는 비워 둬도 됩니다).");
    return false;
  }
  const bool ok = row.topType == "input" || row.topType == "output" ||
                  row.topType == "wire" || row.topType == "reg";
  if (ok) {
    row.isNet = true;
    return true;
  }
  addRowError(errors, file, row.excelRow, "E",
              QString("Top Type '%1'은(는) 지원하지 않습니다.")
                  .arg(row.topType),
              "input/output/wire/reg/concat 중 하나만 쓸 수 있습니다.");
  return false;
}

}  // namespace rowdetail
}  // namespace top
