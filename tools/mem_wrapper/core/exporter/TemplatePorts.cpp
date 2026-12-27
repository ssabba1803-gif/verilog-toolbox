#include "exporter/TemplateInternal.h"

#ifdef MEM_HAS_XLSXWRITER
namespace mem {
namespace tpldetail {

lxw_error writePortsSheet(lxw_workbook* wb, lxw_worksheet* ws,
                          lxw_format* bold) {
  const char* headers[4] = {"Direction", "Bit Depth", "Signal Name",
                            "Role/IP Port"};
  for (uint16_t c = 0; c < 4; ++c) {
    const lxw_error e = worksheet_write_string(ws, 0, c, headers[c], bold);
    if (e != LXW_NO_ERROR) { return e; }
  }
  const double widths[4] = {12, 12, 20, 18};
  setColWidths(ws, widths, 4);
  const struct Row { const char* dir; int width; const char* sig;
                     const char* role; }
      rows[6] = {
    {"input", 1, "clk", "clka"},
    {"input", 1, "en", "ena"},
    {"input", 1, "we", "wea"},
    {"input", 10, "addr", "addra"},
    {"input", 8, "din", "dina"},
    {"output", 8, "dout", "douta"}};
  for (uint32_t i = 0; i < 6; ++i) {
    const uint32_t r = i + 1;
    lxw_error e = writeCell(ws, r, 0, QString::fromUtf8(rows[i].dir), nullptr);
    if (e == LXW_NO_ERROR) {
      e = worksheet_write_number(ws, r, 1, rows[i].width, nullptr);
    }
    if (e == LXW_NO_ERROR) {
      e = writeCell(ws, r, 2, QString::fromUtf8(rows[i].sig), nullptr);
    }
    if (e == LXW_NO_ERROR) {
      e = writeCell(ws, r, 3, QString::fromUtf8(rows[i].role), nullptr);
    }
    if (e != LXW_NO_ERROR) { return e; }
  }
  (void)wb;
  return LXW_NO_ERROR;
}

}  // namespace tpldetail
}  // namespace mem
#endif
