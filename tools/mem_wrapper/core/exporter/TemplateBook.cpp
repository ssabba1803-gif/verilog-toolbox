#include "exporter/TemplateInternal.h"
#include "XlsxCellLimit.h"

#ifdef MEM_HAS_XLSXWRITER
namespace mem {
namespace tpldetail {

lxw_error writeCell(lxw_worksheet* ws, uint32_t r, uint16_t c,
                    const QString& text, lxw_format* fmt) {
  // 공통 Excel 셀 한도(32,767자) 검사.
  if (!toolbox::xlsxCellTextFits(text)) {
    return LXW_ERROR_MAX_STRING_LENGTH_EXCEEDED;
  }
  return worksheet_write_string(ws, r, c, text.toUtf8().constData(), fmt);
}

void setColWidths(lxw_worksheet* ws, const double* widths, int count) {
  for (int c = 0; c < count; ++c) {
    worksheet_set_column(ws, static_cast<lxw_col_t>(c),
        static_cast<lxw_col_t>(c), widths[c], nullptr);
  }
}

bool writeBook(const QString& tempPath, QString& error) {
  lxw_workbook* wb = workbook_new(tempPath.toUtf8().constData());
  if (wb == nullptr) {
    error = "임시 Excel 파일을 만들 수 없습니다.";
    return false;
  }
  lxw_format* bold = workbook_add_format(wb);
  if (bold != nullptr) { format_set_bold(bold); }
  lxw_worksheet* cfg = workbook_add_worksheet(wb, "Memory Config");
  lxw_worksheet* ports = workbook_add_worksheet(wb, "Ports");
  lxw_worksheet* ex = workbook_add_worksheet(wb, "Examples");
  lxw_error err = LXW_NO_ERROR;
  if (cfg == nullptr || ports == nullptr || ex == nullptr) {
    err = LXW_ERROR_PARAMETER_VALIDATION;
  }
  if (err == LXW_NO_ERROR) { err = writeConfigSheet(wb, cfg, bold); }
  if (err == LXW_NO_ERROR) { err = writePortsSheet(wb, ports, bold); }
  if (err == LXW_NO_ERROR) { err = writeExamplesSheet(wb, ex, bold); }
  if (cfg != nullptr) { worksheet_freeze_panes(cfg, 1, 0); }
  if (ports != nullptr) { worksheet_freeze_panes(ports, 1, 0); }
  if (ex != nullptr) { worksheet_freeze_panes(ex, 1, 0); }
  const lxw_error closeErr = workbook_close(wb);
  const lxw_error code = err != LXW_NO_ERROR ? err : closeErr;
  if (code != LXW_NO_ERROR) {
    error = QString("Excel 템플릿 저장에 실패했습니다(코드 %1).")
                .arg(static_cast<int>(code));
    return false;
  }
  return true;
}

}  // namespace tpldetail
}  // namespace mem
#endif
