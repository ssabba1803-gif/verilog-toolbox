#include "parser/RowCond.h"
#include "parser/NetSlice.h"
#include "parser/RowInternal.h"
#include "parser/TokenRules.h"

namespace top {
namespace {

bool isValidTopType(const QString& t) {
  return t == "input" || t == "output" || t == "wire" || t == "reg";
}

void condError(QVector<SourceError>& errors, const QString& file,
               const InputRow& row, const QString& col,
               const QString& cause, const QString& action) {
  rowdetail::addRowError(errors, file, row.excelRow,
                         col.toLatin1().constData(), cause, action);
}

// 기본(OFF) 상태의 종류: 3=일반 넷, 1=NC, 2=NO_PORT, 4=상수 리터럴.
int baseKindOf(const InputRow& row) {
  if (row.isBaseAbsent) { return 2; }
  if (row.isNc) { return 1; }
  if (row.isConst) { return 4; }
  return 3;
}

// 셀 하나를 상태로 해석한다. 빈칸은 오류(조건 열이 있는 시트는 빈칸 금지).
bool parseCell(const InputRow& row, const QString& file, CondCell& c,
               QVector<SourceError>& errors) {
  const QString raw = c.raw.trimmed();
  const QString low = raw.toLower();
  c.onKind = 0;
  c.onNet.clear();
  if (raw.isEmpty()) {
    condError(errors, file, row, c.col,
        QString("조건 열 '%1'이(가) 비어 있습니다.").arg(c.macro),
        "기본과 같아도 그 넷 이름(예: clk) 또는 NC · NO_PORT(별칭 -)를 "
        "반드시 적으세요.");
    return false;
  }
  if (low == "nc") {
    c.onKind = 1;
    return true;
  }
  if (raw == "-" || low == "no_port" || low == "ifndef" ||
      low == "asic_only" || low == "off") {
    c.onKind = 2;
    return true;
  }
  const bool ifdefWord = low == "ifdef" || low == "on";
  if (ifdefWord && baseKindOf(row) != 3) {
    condError(errors, file, row, c.col,
        QString("'%1'은 기본 Top Net Name이 일반 넷인 행에만 쓸 수 있습니다.")
            .arg(raw),
        "기본 넷 이름 또는 NC · NO_PORT · 넷 이름을 적으세요.");
    return false;
  }
  if (ifdefWord) {
    c.onKind = 3;
    c.onNet = row.topNet.trimmed();
    return true;
  }
  if (row.isConst && raw == row.topNet.trimmed()) {
    return true;  // 상수 리터럴 그대로 → 기본과 동일
  }
  const NetTemplate tpl = parseNetTemplate(raw);
  if (!tpl.ok) {
    condError(errors, file, row, c.col,
        QString("조건 열 '%1' 값 '%2'을(를) 해석할 수 없습니다.")
            .arg(c.macro, raw),
        "빈칸 금지 · NC(연결만 /*NC*/) · NO_PORT 또는 -(포트 생략) · "
        "Top에 선언된 넷 이름 중 하나로 적으세요.");
    return false;
  }
  c.onKind = 3;
  c.onNet = raw;
  return true;
}

bool sameAsBase(const InputRow& row, const CondCell& c) {
  if (c.onKind == 0) { return true; }
  if (c.onKind != baseKindOf(row)) { return false; }
  if (c.onKind != 3) { return true; }
  return c.onNet == row.topNet.trimmed();
}

}  // namespace

bool isNoPortToken(const QString& text) {
  const QString t = text.trimmed();
  return t == "-" || t.compare(QLatin1String("no_port"),
                               Qt::CaseInsensitive) == 0;
}

bool checkCond(InputRow& row, const QString& file,
               QVector<SourceError>& errors) {
  row.cond = CondCell();
  if (row.conds.isEmpty() && row.isBaseAbsent) {
    condError(errors, file, row, "D",
        "Top Net Name이 NO_PORT(-)인데 조건 열(USE_FPGA 등)에 연결할 넷 · "
        "NC · NO_PORT가 없습니다.",
        "조건 열에 ON 시 연결할 넷 이름이나 NC/NO_PORT를 적으세요.");
    return false;
  }
  if (row.conds.isEmpty()) { return true; }
  bool ok = true;
  CondCell effective;
  int effectiveCount = 0;
  for (CondCell& c : row.conds) {
    if (!parseCell(row, file, c, errors)) { ok = false; continue; }
    if (sameAsBase(row, c)) { continue; }
    ++effectiveCount;
    if (effectiveCount == 1) { effective = c; }
  }
  if (!ok) { return false; }
  if (effectiveCount > 1) {
    condError(errors, file, row, effective.col,
        "한 행에서 조건 열 2개 이상이 기본과 다른 값을 지정했습니다.",
        "한 행의 연결이 바뀌는 매크로 열은 하나만 두고, 나머지 조건 열에는 "
        "기본과 같은 넷 이름을 적으세요.");
    return false;
  }
  if (effectiveCount == 0) { return true; }
  if (row.isBaseAbsent && effective.onKind == 2) {
    condError(errors, file, row, effective.col,
        "Top Net Name이 NO_PORT(-)이고 조건 열도 NO_PORT라 두 상태 모두 "
        "연결이 없습니다.",
        "조건 열에 ON 시 연결할 넷 이름 또는 NC를 적으세요.");
    return false;
  }
  if (effective.onKind == 3 && baseKindOf(row) != 3 &&
      !isValidTopType(row.topType)) {
    condError(errors, file, row, "E",
        "조건 열에 넷 이름을 쓰려면 Top Type이 input/output/wire/reg여야 "
        "합니다.",
        "Top Type을 input/output/wire/reg 중 하나로 적으세요.");
    return false;
  }
  effective.valid = true;
  row.cond = effective;
  return true;
}

}  // namespace top
