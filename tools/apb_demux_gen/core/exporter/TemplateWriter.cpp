#include "exporter/TemplateWriter.h"
#include <QDir>
#include <QFile>
#include <QSaveFile>
#include <QUuid>
#ifdef ADG_HAS_XLSXWRITER
#include <xlsxwriter.h>
#include "api/DemuxBuilder.h"

namespace apb_demux {
namespace {

lxw_error writeGuide(lxw_worksheet* ws, lxw_format* bold) {
  const char* lines[12] = {
      "APB Demux Gen 템플릿 사용법",
      "1) [APB Demux] 시트 2행부터 한 줄에 슬레이브 하나를 적습니다.",
      "2) SubTop: apb_demux_<SubTop>.v 파일/모듈 이름 (예: A1A, A2B1)",
      "   쉼표 다중(A1A,A1B) 또는 전체 공통 ALL / * 도 사용합니다.",
      "3) Algorithm: 유효한 Verilog 식별자. 포트 PSEL_<Algorithm> 이 됩니다.",
      "   Define 자동 생성: APB_<ALG>_BASE/END (여러 SubTop에 펼쳐도 1번)",
      "4) BASE/END: 16비트 hex 0x0000~0xFFFF. 펼친 SubTop 안에서 겹치면 오류.",
      "5) Description: 선택 메모(생성 코드에는 쓰지 않습니다).",
      "6) 생성 결과: apb_demux_<SubTop>.v + apb_demux_top.v + global_define.vh",
      "   apb_demux_top.v: SubTop별 PSEL_<SubTop> 원-핫 선택(ALL/다중 제외).",
      "7) Master 포트: PSEL_M, PADDR_M[15:0], PREADY_M, PRDATA_M[31:0],",
      "   PSLVERR_M; 미매핑: PREADY_M=1, PRDATA_M=0, PSLVERR_M=0 (assign)"};
  const lxw_error head = worksheet_write_string(ws, 0, 0, lines[0], bold);
  if (head != LXW_NO_ERROR) { return head; }
  for (uint32_t i = 1; i < 12; ++i) {
    const lxw_error e = worksheet_write_string(ws, i, 0, lines[i], nullptr);
    if (e != LXW_NO_ERROR) { return e; }
  }
  worksheet_set_column(ws, 0, 0, 104, nullptr);
  return LXW_NO_ERROR;
}

lxw_error writeMainSheet(lxw_worksheet* ws, lxw_format* bold) {
  const char* headers[5] = {"SubTop", "Algorithm", "BASE", "END",
                            "Description"};
  for (uint16_t c = 0; c < 5; ++c) {
    const lxw_error e = worksheet_write_string(ws, 0, c, headers[c], bold);
    if (e != LXW_NO_ERROR) { return e; }
  }
  const QVector<RawRow> rows = templateSampleRows();
  for (uint32_t i = 0; i < static_cast<uint32_t>(rows.size()); ++i) {
    const RawRow& r = rows.at(i);
    const QString cells[5] = {r.subTop, r.algorithm, r.baseText, r.endText,
                              r.description};
    for (uint16_t c = 0; c < 5; ++c) {
      const lxw_error e = worksheet_write_string(
          ws, i + 1, c, cells[c].toUtf8().constData(), nullptr);
      if (e != LXW_NO_ERROR) { return e; }
    }
  }
  const double widths[5] = {10, 13, 10, 10, 28};
  for (uint16_t c = 0; c < 5; ++c) {
    worksheet_set_column(ws, c, c, widths[c], nullptr);
  }
  worksheet_freeze_panes(ws, 1, 0);
  return LXW_NO_ERROR;
}

bool writeBook(const QString& tempPath, QString& error) {
  lxw_workbook* wb = workbook_new(tempPath.toUtf8().constData());
  if (wb == nullptr) {
    error = QStringLiteral("임시 Excel 파일을 만들 수 없습니다.");
    return false;
  }
  lxw_format* bold = workbook_add_format(wb);
  if (bold != nullptr) { format_set_bold(bold); }
  lxw_worksheet* main = workbook_add_worksheet(wb, "APB Demux");
  lxw_worksheet* guide = workbook_add_worksheet(wb, "Guide");
  lxw_error err = LXW_NO_ERROR;
  if (main == nullptr) { err = LXW_ERROR_PARAMETER_VALIDATION; }
  if (err == LXW_NO_ERROR && guide == nullptr) {
    err = LXW_ERROR_PARAMETER_VALIDATION;
  }
  if (err == LXW_NO_ERROR) { err = writeMainSheet(main, bold); }
  if (err == LXW_NO_ERROR) { err = writeGuide(guide, bold); }
  const lxw_error closeErr = workbook_close(wb);
  const lxw_error code = err != LXW_NO_ERROR ? err : closeErr;
  if (code != LXW_NO_ERROR) {
    error = QString("Excel 템플릿 저장에 실패했습니다(코드 %1).")
                .arg(static_cast<int>(code));
    return false;
  }
  return true;
}

}  // namespace

bool writeTemplateXlsx(const QString& path, QString& error) {
  error.clear();
  if (path.isEmpty()) {
    error = QStringLiteral("저장할 템플릿 경로가 비어 있습니다.");
    return false;
  }
  const QString tempPath = QDir::tempPath() +
      QString("/vt_apb_demux_tpl_%1.xlsx")
          .arg(QUuid::createUuid().toString(QUuid::Id128));
  if (!writeBook(tempPath, error)) { return false; }
  QFile in(tempPath);
  const bool readOk = in.open(QIODevice::ReadOnly);
  const QByteArray data = readOk ? in.readAll() : QByteArray();
  in.close();
  QFile::remove(tempPath);
  if (!readOk || data.isEmpty()) {
    error = QStringLiteral("임시 Excel 파일을 읽지 못했습니다.");
    return false;
  }
  QSaveFile out(path);
  if (!out.open(QIODevice::WriteOnly) ||
      out.write(data) != data.size() || !out.commit()) {
    error = QStringLiteral("템플릿 파일을 저장하지 못했습니다: ") +
            out.errorString();
    return false;
  }
  return true;
}

}  // namespace apb_demux
#else
namespace apb_demux {
bool writeTemplateXlsx(const QString&, QString& error) {
  error = QStringLiteral("libxlsxwriter가 없어 템플릿을 저장할 수 없습니다.");
  return false;
}
}  // namespace apb_demux
#endif
