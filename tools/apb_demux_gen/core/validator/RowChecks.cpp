#include "validator/RowChecks.h"
#include "parser/Hex16.h"
#include "parser/Ident.h"
#include "validator/SubTopRules.h"

namespace apb_demux {
namespace vdetail {
namespace {

const QString kTplAction =
    QStringLiteral("[Excel 템플릿 다운로드] 양식을 참고해 값을 고치세요.");

void addIssue(DemuxResult& res, Issue e) {
  res.issues.append(e);
}

void addSimple(DemuxResult& res, int idx, const QString& column,
               const QString& message, const QString& note,
               const QString& cause) {
  addRowError(res, idx, column, message, note, cause, kTplAction);
}

Issue makeIssue(const Row& row, const QString& column, const QString& message,
                const QString& note, const QString& cause) {
  Issue e;
  e.row = row.excelRow;
  e.column = column;
  e.message = message;
  e.note = note;
  e.cause = cause;
  e.action = kTplAction;
  return e;
}

void checkAlgorithm(DemuxResult& res, int idx) {
  const Row& row = res.rows.at(idx);
  if (row.algorithm.isEmpty()) {
    addSimple(res, idx, QStringLiteral("Algorithm"),
        QString("행 %1: Algorithm이 비어 있습니다 (생성 차단)")
            .arg(row.excelRow),
        QStringLiteral("빈 Algorithm"),
        QStringLiteral("Algorithm 값이 비어 있습니다."));
    return;
  }
  // PORT PSEL_<Algorithm>이 마스터 PSEL_M과 엇기지 않도록 M을 막는다.
  if (row.algorithm.compare(QLatin1String("M"), Qt::CaseInsensitive) == 0) {
    addSimple(res, idx, QStringLiteral("Algorithm"),
        QString("%1 · %2: Algorithm에 'M'은 쓸 수 없습니다 (생성 차단)")
            .arg(row.subTop, row.algorithm),
        QStringLiteral("예약된 이름"),
        QStringLiteral("Algorithm 'M'은 마스터 포트 PSEL_M·PADDR_M과 "
                       "겹칩니다."));
    return;
  }
  if (isReservedWord(row.algorithm)) {
    addSimple(res, idx, QStringLiteral("Algorithm"),
        QString("%1 · %2: Algorithm이 Verilog 예약어입니다 (생성 차단)")
            .arg(row.subTop, row.algorithm),
        QStringLiteral("예약어"),
        QString("'%1'은 Verilog 예약어입니다.").arg(row.algorithm));
    return;
  }
  if (isSimpleIdentifier(row.algorithm)) { return; }
  addSimple(res, idx, QStringLiteral("Algorithm"),
      QString("%1 · %2: Algorithm이 Verilog 식별자가 아닙니다 (생성 차단)")
          .arg(row.subTop, row.algorithm),
      QStringLiteral("비식별자"),
      QString("Algorithm '%1'는 영문·숫자·밑줄만 쓰고 영문/밑줄로 시작해야 합니다.")
          .arg(row.algorithm));
}

void checkOneRange(DemuxResult& res, int idx, bool isBase) {
  Row& row = res.rows[idx];
  const QString text = isBase ? row.baseText : row.endText;
  const QString col = isBase ? QStringLiteral("BASE")
                             : QStringLiteral("END");
  quint16 value = 0;
  QString cause;
  if (!parseHex16(text, value, cause)) {
    addRowError(res, idx, col,
        QString("%1 · %2 — %3: %4 (생성 차단)")
            .arg(row.subTop, row.algorithm, col, cause),
        col + QStringLiteral(" 오류"), cause,
        QStringLiteral("BASE/END는 16비트 hex(0x0000~0xFFFF)로 적으세요."));
    return;
  }
  if (isBase) { row.base = value; row.baseOk = true; }
  else { row.end = value; row.endOk = true; }
}

}  // namespace

void addRowError(DemuxResult& res, int rowIndex, const QString& column,
                 const QString& message, const QString& note,
                 const QString& cause, const QString& action) {
  Row& row = res.rows[rowIndex];
  Issue e = makeIssue(row, column, message, note, cause);
  e.action = action;
  addIssue(res, e);
  row.errorCount += 1;
  if (!note.isEmpty()) { row.notes << note; }
}

Row makeRow(const RawRow& raw) {
  Row r;
  r.excelRow = raw.excelRow;
  r.subTop = raw.subTop;
  r.algorithm = raw.algorithm;
  r.baseText = raw.baseText;
  r.endText = raw.endText;
  r.description = raw.description;
  subrules::parseSubTop(raw.subTop, r.all, r.targets);
  r.defineBase = definePrefix(r.algorithm) + QStringLiteral("_BASE");
  r.defineEnd = definePrefix(r.algorithm) + QStringLiteral("_END");
  return r;
}

void checkRowFields(DemuxResult& res, int rowIndex) {
  subrules::checkSubTopTokens(res, rowIndex);
  checkAlgorithm(res, rowIndex);
  checkOneRange(res, rowIndex, true);
  checkOneRange(res, rowIndex, false);
  Row& row = res.rows[rowIndex];
  if (!row.baseOk || !row.endOk || row.base <= row.end) { return; }
  addRowError(res, rowIndex, QStringLiteral("BASE"),
      QString("%1 · %2 — BASE(%3)가 END(%4)보다 큽니다 (생성 차단)")
          .arg(row.subTop, row.algorithm, row.baseHex(), row.endHex()),
      QStringLiteral("BASE>END"),
      QString("BASE %1 > END %2 (주소 범위 역전).")
          .arg(row.baseHex(), row.endHex()),
      QStringLiteral("BASE가 END보다 작거나 같도록 고치세요."));
}

}  // namespace vdetail
}  // namespace apb_demux
