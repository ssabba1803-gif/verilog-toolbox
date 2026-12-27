#include "exporter/TemplateInternal.h"

#ifdef MEM_HAS_XLSXWRITER
namespace mem {
namespace tpldetail {

lxw_error writeConfigSheet(lxw_workbook* wb, lxw_worksheet* ws,
                           lxw_format* bold) {
  const char* headers[3] = {"Setting", "Value", "Notes"};
  for (uint16_t c = 0; c < 3; ++c) {
    const lxw_error e = worksheet_write_string(ws, 0, c, headers[c], bold);
    if (e != LXW_NO_ERROR) { return e; }
  }
  const double widths[3] = {18, 20, 46};
  setColWidths(ws, widths, 3);
  const struct Row { const char* key; const char* val; const char* note; }
      rows[8] = {
    {"Module Name", "sram_1p_example", "모듈(Verilog module) 이름"},
    {"Memory Type", "SRAM_1P", "SRAM_1P / SRAM_2P / ROM / SDRAM / DRAM"},
    {"Depth", "1024", "단어 수 (2 ~ 1,048,576)"},
    {"Width", "8", "단어 비트 폭 (1 ~ 1024)"},
    {"Addr Width", "auto", "비우거나 auto = Depth로 자동 계산"},
    {"Init File", "", "ROM 전용: .hex 또는 .coe (xlsx와 같은 폴더)"},
    {"IP Module Name", "blk_mem_gen", "FPGA_MEM에서 인스턴스할 Xilinx IP"},
    {"Mode Options", "READ_FIRST", "READ_FIRST / WRITE_FIRST / NO_CHANGE"}};
  for (uint32_t i = 0; i < 8; ++i) {
    const uint32_t r = i + 1;
    lxw_error e = writeCell(ws, r, 0, QString::fromUtf8(rows[i].key), nullptr);
    if (e == LXW_NO_ERROR) {
      e = writeCell(ws, r, 1, QString::fromUtf8(rows[i].val), nullptr);
    }
    if (e == LXW_NO_ERROR) {
      e = writeCell(ws, r, 2, QString::fromUtf8(rows[i].note), nullptr);
    }
    if (e != LXW_NO_ERROR) { return e; }
  }
  (void)wb;
  return LXW_NO_ERROR;
}

}  // namespace tpldetail
}  // namespace mem
#endif
