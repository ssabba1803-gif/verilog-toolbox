#include "ExcelSheets.h"
#include <cstdint>
#include <string>

#ifdef VPE_HAS_XLSXWRITER
#include "PortsTable.h"

namespace vpe {
namespace {
const int kPortsColumns = 6;

lxw_error writeBitDepthCell(lxw_worksheet* ws, uint32_t r,
                            const std::string& text) {
  double value = 0.0;
  if (isNumericText(text) && parseDoubleStrict(text, value)) {
    return worksheet_write_number(ws, r, 1, value, nullptr);
  }
  return worksheet_write_string(ws, r, 1, text.c_str(), nullptr);
}

lxw_error writeOptional(lxw_worksheet* ws, uint32_t r, lxw_col_t c,
                        const std::string& text) {
  if (text.empty()) { return LXW_NO_ERROR; }
  return worksheet_write_string(ws, r, c, text.c_str(), nullptr);
}

lxw_error setPortsColumnWidths(lxw_worksheet* ws) {
  const lxw_col_t first[kPortsColumns] = {0, 1, 2, 3, 4, 5};
  const double widths[kPortsColumns] = {12, 12, 32, 24, 12, 24};
  lxw_error err = LXW_NO_ERROR;
  for (int i = 0; i < kPortsColumns; ++i) {
    if (err != LXW_NO_ERROR) { return err; }
    err = worksheet_set_column(ws, first[i], first[i], widths[i], nullptr);
  }
  return err;
}
}  // namespace

lxw_error writePortsSheet(lxw_workbook* wb, const std::string& name,
                          const ModuleInfo& module) {
  lxw_worksheet* ws = workbook_add_worksheet(wb, name.c_str());
  if (ws == nullptr) { return LXW_ERROR_PARAMETER_VALIDATION; }
  lxw_format* bold = workbook_add_format(wb);
  if (bold == nullptr) { return LXW_ERROR_MEMORY_MALLOC_FAILED; }
  format_set_bold(bold);
  // 오른쪽 세 열(Top Net Name · Top Type · Connected To)은 Top 연동 결과.
  const char* headers[kPortsColumns] = {
      "Direction", "Bit Depth", "Signal Name", "Top Net Name", "Top Type",
      "Connected To"};
  for (int c = 0; c < kPortsColumns; ++c) {
    lxw_error err = worksheet_write_string(ws, 0,
        static_cast<lxw_col_t>(c), headers[c], bold);
    if (err != LXW_NO_ERROR) { return err; }
  }
  auto rows = buildPortsRows(module);
  for (size_t i = 0; i < rows.size(); ++i) {
    uint32_t r = static_cast<uint32_t>(i) + 1;
    const PortsRow& row = rows[i];
    lxw_error err = worksheet_write_string(ws, r, 0,
        row.direction.c_str(), nullptr);
    if (err != LXW_NO_ERROR) { return err; }
    err = writeBitDepthCell(ws, r, row.bitDepth);
    if (err != LXW_NO_ERROR) { return err; }
    err = worksheet_write_string(ws, r, 2, row.name.c_str(), nullptr);
    if (err != LXW_NO_ERROR) { return err; }
    err = writeOptional(ws, r, 3, row.topNetName);
    if (err != LXW_NO_ERROR) { return err; }
    err = writeOptional(ws, r, 4, row.topType);
    if (err != LXW_NO_ERROR) { return err; }
    err = writeOptional(ws, r, 5, row.connectedTo);
    if (err != LXW_NO_ERROR) { return err; }
  }
  lxw_error err = worksheet_autofilter(ws, 0, 0,
      static_cast<uint32_t>(rows.size()), kPortsColumns - 1);
  if (err != LXW_NO_ERROR) { return err; }
  worksheet_freeze_panes(ws, 1, 0);
  return setPortsColumnWidths(ws);
}
}  // namespace vpe
#endif
