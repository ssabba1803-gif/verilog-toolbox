#include "validator/MapValidator.h"
#include "parser/RangeUtil.h"
#include "types/Access.h"
#include "types/AddressConstants.h"

namespace apb {
namespace {

bool allHex(const QString& s) {
  if (s.isEmpty() || s.size() > 2) { return false; }
  for (const QChar c : s) {
    const bool digit = c >= QLatin1Char('0') && c <= QLatin1Char('9');
    const bool upper = c >= QLatin1Char('A') && c <= QLatin1Char('F');
    const bool lower = c >= QLatin1Char('a') && c <= QLatin1Char('f');
    if (!digit && !upper && !lower) { return false; }
  }
  return true;
}

bool hexPrefix(const QString& t, int skip) {
  const QString head = t.left(skip);
  return head.toLower() == QLatin1String("0x") ||
         (skip == 3 && head.toLower() == QLatin1String("8'h"));
}

bool parseResetValue(const QString& text, int& out) {
  const QString t = text.trimmed();
  const int skip = t.toLower().startsWith(QLatin1String("0x")) ? 2
      : (t.toLower().startsWith(QLatin1String("8'h")) ? 3 : 0);
  if (skip > 0 && hexPrefix(t, skip) && allHex(t.mid(skip))) {
    out = t.mid(skip).toInt(nullptr, 16);
    return out >= 0 && out <= kMaxInitial;
  }
  if (skip > 0) { return false; }
  const IntStatus st = parseIntStrict(t, kMaxInitial, out);
  return st == IntStatus::Ok;
}

QString resetCause(const QString& text) {
  return QString("Reset 값 '%1'은(는) 0~255(8비트) 형식이 아닙니다")
      .arg(text);
}

}  // namespace

void MapValidator::validateAccess(AddressRow& row,
                                  QVector<ValidationError>& errors) {
  const QString t = row.accessText.trimmed();
  row.accessText = t;
  row.accessValid = true;
  row.hasAccess = false;
  if (t.isEmpty()) { return; }
  Access parsed = Access::RW;
  if (parseAccess(t, parsed)) {
    row.access = parsed;
    row.hasAccess = true;
    return;
  }
  row.accessValid = false;
  appendRowError(errors, cellRef(5, row.excelRow), row.address,
                 QString("Access 값 '%1'은(는) 허용되지 않습니다").arg(t),
                 "RW(읽고 쓰기) · RO(읽기 전용) · W1C(1 쓰면 0으로 초기화) · "
                 "RC(읽으면 0으로 초기화) 중 하나를 입력하거나 빈칸으로 "
                 "두세요.");
}

void MapValidator::validateReset(AddressRow& row,
                                 QVector<ValidationError>& errors) {
  const QString t = row.resetText.trimmed();
  row.resetText = t;
  row.resetValid = true;
  if (t.isEmpty()) {
    row.initial = row.initialDec;
    return;
  }
  int value = 0;
  if (parseResetValue(t, value)) {
    row.initial = value;
    return;
  }
  row.resetValid = false;
  appendRowError(errors, cellRef(6, row.excelRow), row.address,
                 resetCause(t),
                 "0~255 숫자, 0x00~0xFF, 또는 8'h00~8'hFF 형식으로 "
                 "입력하세요(비우면 Initial Value DEC 값을 씁니다).");
}

}  // namespace apb
