#include "ExcelSheets.h"
#include <cstdint>
#include <string>

#ifdef VPE_HAS_XLSXWRITER
#include "PortsTable.h"

namespace vpe {
namespace {
const int kBaseCols = 6;
const int kTopCols = 7;

lxw_error writeBitDepthCell(lxw_worksheet* ws, uint32_t r,
                            const std::string& text, lxw_format* fmt) {
  double value = 0.0;
  if (isNumericText(text) && parseDoubleStrict(text, value)) {
    return worksheet_write_number(ws, r, 1, value, fmt);
  }
  return worksheet_write_string(ws, r, 1, text.c_str(), fmt);
}

lxw_error writeOptional(lxw_worksheet* ws, uint32_t r, lxw_col_t c,
                        const std::string& text, lxw_format* fmt) {
  if (text.empty()) { return LXW_NO_ERROR; }
  return worksheet_write_string(ws, r, c, text.c_str(), fmt);
}
lxw_error setPortsColumnWidths(lxw_worksheet* ws, int cols) {
  const double widths[8] = {12, 12, 32, 24, 12, 24, 40, 14};
  lxw_error err = LXW_NO_ERROR;
  for (int i = 0; i < cols && err == LXW_NO_ERROR; ++i) {
    err = worksheet_set_column(ws, static_cast<lxw_col_t>(i),
                               static_cast<lxw_col_t>(i), widths[i], nullptr);
  }
  return err;
}
lxw_format* makeYellow(lxw_workbook* wb) {
  lxw_format* f = workbook_add_format(wb);
  if (f == nullptr) { return nullptr; }
  format_set_bg_color(f, 0xFFFF00);
  format_set_pattern(f, LXW_PATTERN_SOLID);
  return f;
}
}  // namespace

lxw_error writePortsSheet(lxw_workbook* wb, const std::string& name,
                          const ModuleInfo& module) {
  lxw_worksheet* ws = workbook_add_worksheet(wb, name.c_str());
  if (ws == nullptr) { return LXW_ERROR_PARAMETER_VALIDATION; }
  lxw_format* bold = workbook_add_format(wb);
  if (bold == nullptr) { return LXW_ERROR_MEMORY_MALLOC_FAILED; }
  format_set_bold(bold);
  const auto rows = buildPortsRows(module);
  const bool top = hasTopLinkColumns(rows);
  bool hasFpga = false;
  for (const PortsRow& r : rows) {
    if (!r.useFpga.empty()) { hasFpga = true; }
  }
  std::vector<std::string> headers = {"Direction", "Bit Depth",
      "Signal Name", "Top Net Name", "Top Type", "Connected To"};
  if (top) { headers.push_back("점검"); }
  if (hasFpga) { headers.push_back("USE_FPGA"); }
  const int cols = static_cast<int>(headers.size());
  for (int c = 0; c < cols; ++c) {
    lxw_error err = worksheet_write_string(ws, 0,
        static_cast<lxw_col_t>(c), headers[static_cast<size_t>(c)].c_str(),
        bold);
    if (err != LXW_NO_ERROR) { return err; }
  }
  const int checkCol = top ? 6 : -1;
  const int fpgaCol = hasFpga ? cols - 1 : -1;
  lxw_format* hl = makeYellow(wb);
  for (size_t i = 0; i < rows.size(); ++i) {
    const uint32_t r = static_cast<uint32_t>(i) + 1;
    const PortsRow& row = rows[i];
    lxw_format* fmt = row.checkNote.empty() ? nullptr : hl;
    lxw_error err = worksheet_write_string(ws, r, 0,
        row.direction.c_str(), fmt);
    if (err != LXW_NO_ERROR) { return err; }
    err = writeBitDepthCell(ws, r, row.bitDepth, fmt);
    if (err != LXW_NO_ERROR) { return err; }
    err = worksheet_write_string(ws, r, 2, row.name.c_str(), fmt);
    if (err != LXW_NO_ERROR) { return err; }
    err = writeOptional(ws, r, 3, row.topNetName, fmt);
    if (err != LXW_NO_ERROR) { return err; }
    err = writeOptional(ws, r, 4, row.topType, fmt);
    if (err != LXW_NO_ERROR) { return err; }
    err = writeOptional(ws, r, 5, row.connectedTo, fmt);
    if (err != LXW_NO_ERROR) { return err; }
    err = LXW_NO_ERROR;
    if (checkCol >= 0) {
      err = writeOptional(ws, r, static_cast<lxw_col_t>(checkCol),
                          row.checkNote, fmt);
    }
    if (err != LXW_NO_ERROR) { return err; }
    err = LXW_NO_ERROR;
    if (fpgaCol >= 0) {
      err = writeOptional(ws, r, static_cast<lxw_col_t>(fpgaCol),
                          row.useFpga, fmt);
    }
    if (err != LXW_NO_ERROR) { return err; }
  }
  lxw_error err = worksheet_autofilter(ws, 0, 0,
      static_cast<uint32_t>(rows.size()), static_cast<lxw_col_t>(cols - 1));
  if (err != LXW_NO_ERROR) { return err; }
  worksheet_freeze_panes(ws, 1, 0);
  return setPortsColumnWidths(ws, cols);
}
}  // namespace vpe
#endif
