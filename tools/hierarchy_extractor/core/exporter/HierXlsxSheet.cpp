#include "HierXlsxWriter.h"
#ifdef HIER_HAS_XLSXWRITER
#include <xlsxwriter.h>
#include <cstdlib>
#include <string>
#include <vector>

namespace hv {
namespace {

size_t colCount(const SheetModel& sheet) {
  size_t n = sheet.headers.size();
  for (const auto& row : sheet.rows) {
    if (row.size() > n) { n = row.size(); }
  }
  return n;
}

bool isNumberText(const std::string& s, double& v) {
  if (s.empty() || s.size() > 15) { return false; }
  char* end = nullptr;
  v = std::strtod(s.c_str(), &end);
  return end != nullptr && *end == '\0';
}

lxw_error writeRow(lxw_worksheet* ws, uint32_t r,
                   const std::vector<std::string>& row, lxw_format* fmt) {
  for (size_t c = 0; c < row.size(); ++c) {
    double v = 0.0;
    const lxw_col_t col = static_cast<lxw_col_t>(c);
    lxw_error err = LXW_NO_ERROR;
    if (isNumberText(row[c], v)) {
      err = worksheet_write_number(ws, r, col, v, fmt);
    } else {
      err = worksheet_write_string(ws, r, col, row[c].c_str(), fmt);
    }
    if (err != LXW_NO_ERROR) { return err; }
  }
  return LXW_NO_ERROR;
}

}  // namespace

int writeXlsxSheet(::lxw_workbook* wb, const SheetModel& sheet) {
  lxw_worksheet* ws = workbook_add_worksheet(wb, sheet.name.c_str());
  if (ws == nullptr) {
    return static_cast<int>(LXW_ERROR_PARAMETER_VALIDATION);
  }
  lxw_format* bold = workbook_add_format(wb);
  if (bold == nullptr) {
    return static_cast<int>(LXW_ERROR_MEMORY_MALLOC_FAILED);
  }
  format_set_bold(bold);
  lxw_error err = writeRow(ws, 0, sheet.headers, bold);
  if (err != LXW_NO_ERROR) { return static_cast<int>(err); }
  for (size_t i = 0; i < sheet.rows.size(); ++i) {
    err = writeRow(ws, static_cast<uint32_t>(i + 1), sheet.rows[i], nullptr);
    if (err != LXW_NO_ERROR) { return static_cast<int>(err); }
  }
  const size_t cols = colCount(sheet);
  for (size_t c = 0; c < cols; ++c) {
    const lxw_col_t col = static_cast<lxw_col_t>(c);
    err = worksheet_set_column(ws, col, col, 34.0, nullptr);
    if (err != LXW_NO_ERROR) { return static_cast<int>(err); }
  }
  worksheet_freeze_panes(ws, 1, 0);
  if (sheet.rows.empty() || cols == 0) { return 0; }
  return static_cast<int>(worksheet_autofilter(ws, 0, 0,
      static_cast<uint32_t>(sheet.rows.size()),
      static_cast<lxw_col_t>(cols - 1)));
}

}  // namespace hv
#endif
