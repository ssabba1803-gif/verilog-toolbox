#include "exporter/TemplateInternal.h"

#ifdef BP_HAS_XLSXWRITER
#include <xlsxwriter.h>
#include "parser/TextRules.h"

namespace bypass {
namespace tpldetail {
namespace {

const int kCols = 6;

lxw_error writeHeader(lxw_workbook* wb, lxw_worksheet* ws) {
  lxw_format* bold = workbook_add_format(wb);
  if (bold == nullptr) { return LXW_ERROR_MEMORY_MALLOC_FAILED; }
  format_set_bold(bold);
  const char* headers[kCols] = {"Direction", "Bit Depth", "Signal Name",
                                "Top Net Name", "Top Type", "Bypass"};
  for (int c = 0; c < kCols; ++c) {
    const lxw_error err = worksheet_write_string(
        ws, 0, static_cast<lxw_col_t>(c), headers[c], bold);
    if (err != LXW_NO_ERROR) { return err; }
  }
  return LXW_NO_ERROR;
}

lxw_error writePortRow(lxw_worksheet* ws, uint32_t r,
                       const BypassPort& p) {
  lxw_error err = worksheet_write_string(ws, r, 0,
      p.direction.toUtf8().constData(), nullptr);
  if (err != LXW_NO_ERROR) { return err; }
  if (isAllDigits(p.bitDepth)) {
    err = worksheet_write_number(ws, r, 1, p.bitDepth.toDouble(), nullptr);
  } else {
    err = worksheet_write_string(ws, r, 1,
        p.bitDepth.toUtf8().constData(), nullptr);
  }
  if (err != LXW_NO_ERROR) { return err; }
  err = worksheet_write_string(ws, r, 2,
      p.signal.toUtf8().constData(), nullptr);
  if (err != LXW_NO_ERROR) { return err; }
  if (p.bypassSpec.isEmpty()) { return LXW_NO_ERROR; }
  return worksheet_write_string(ws, r, 5,
      p.bypassSpec.toUtf8().constData(), nullptr);
}

lxw_error writeRows(lxw_worksheet* ws, const Design* design, int& rows) {
  if (design == nullptr) { return LXW_NO_ERROR; }
  for (const BypassPort& p : design->ports) {
    const lxw_error err = writePortRow(ws, static_cast<uint32_t>(rows) + 1, p);
    if (err != LXW_NO_ERROR) { return err; }
    ++rows;
  }
  return LXW_NO_ERROR;
}

}  // namespace

bool writeBook(const QString& tempPath, const Design* design,
               QString& error) {
  lxw_workbook* wb = workbook_new(tempPath.toUtf8().constData());
  if (wb == nullptr) {
    error = "임시 Excel 파일을 만들 수 없습니다.";
    return false;
  }
  lxw_worksheet* ws = workbook_add_worksheet(wb, "Ports");
  lxw_error err = ws == nullptr ? LXW_ERROR_PARAMETER_VALIDATION
                                : writeHeader(wb, ws);
  const double widths[kCols] = {12, 12, 32, 24, 12, 18};
  for (int c = 0; c < kCols && err == LXW_NO_ERROR; ++c) {
    err = worksheet_set_column(ws, static_cast<lxw_col_t>(c),
        static_cast<lxw_col_t>(c), widths[c], nullptr);
  }
  int rows = 0;
  if (err == LXW_NO_ERROR) { err = writeRows(ws, design, rows); }
  if (err == LXW_NO_ERROR)
    err = worksheet_autofilter(ws, 0, 0, static_cast<uint32_t>(rows),
                               kCols - 1);
  worksheet_freeze_panes(ws, 1, 0);
  const lxw_error closeErr = workbook_close(wb);
  if (err != LXW_NO_ERROR || closeErr != LXW_NO_ERROR) {
    error = QString("Excel 템플릿 저장에 실패했습니다(코드 %1).")
                .arg(static_cast<int>(err != LXW_NO_ERROR ? err : closeErr));
    return false;
  }
  return true;
}
}  // namespace tpldetail
}  // namespace bypass
#endif
