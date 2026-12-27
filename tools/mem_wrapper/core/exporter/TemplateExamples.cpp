#include "exporter/TemplateInternal.h"

#ifdef MEM_HAS_XLSXWRITER
namespace mem {
namespace tpldetail {
namespace {

const char* kExHeaders[9] = {
    "Memory Type", "Module Name", "Depth", "Width", "Addr Width",
    "Init File", "IP Module Name", "Mode Options",
    "Default Ports (Signal=Role:Dir:Width)"};

const char* kExRows[5][9] = {
  {"SRAM_1P", "sram_1p_example", "1024", "8", "auto", "-", "blk_mem_gen",
   "READ_FIRST",
   "clk=clka:input:1; en=ena:input:1; we=wea:input:1; "
   "addr=addra:input:10; din=dina:input:8; dout=douta:output:8"},
  {"SRAM_2P", "sram_2p_example", "1024", "8", "auto", "-", "blk_mem_gen",
   "READ_FIRST",
   "clka=clka:input:1; ena=ena:input:1; wea=wea:input:1; "
   "addra=addra:input:10; dina=dina:input:8; clkb=clkb:input:1; "
   "enb=enb:input:1; addrb=addrb:input:10; doutb=doutb:output:8"},
  {"ROM", "rom_example", "1024", "8", "auto", "rom_init.hex", "blk_mem_gen",
   "READ_FIRST",
   "clka=clka:input:1; ena=ena:input:1; addra=addra:input:10; "
   "douta=douta:output:8"},
  {"SDRAM", "sdram_wrapper", "4096", "16", "auto", "-", "mig_7series_0",
   "WRITE_FIRST",
   "clk=clk:input:1; rst=rst:input:1; en=en:input:1; we=we:input:1; "
   "addr=addr:input:12; wdata=wdata:input:16; rdata=rdata:output:16; "
   "valid=valid:output:1"},
  {"DRAM", "dram_wrapper", "65536", "32", "auto", "-", "mig_7series_0",
   "WRITE_FIRST",
   "clk=clk:input:1; rst=rst:input:1; en=en:input:1; we=we:input:1; "
   "addr=addr:input:16; wdata=wdata:input:32; rdata=rdata:output:32; "
   "valid=valid:output:1"}};

}  // namespace

lxw_error writeExamplesSheet(lxw_workbook* wb, lxw_worksheet* ws,
                             lxw_format* bold) {
  for (uint16_t c = 0; c < 9; ++c) {
    const lxw_error e = worksheet_write_string(ws, 0, c, kExHeaders[c], bold);
    if (e != LXW_NO_ERROR) { return e; }
  }
  const double widths[9] = {12, 18, 8, 8, 11, 14, 16, 14, 80};
  setColWidths(ws, widths, 9);
  for (uint32_t r = 0; r < 5; ++r) {
    for (uint16_t c = 0; c < 9; ++c) {
      const lxw_error e = worksheet_write_string(
          ws, r + 1, c, kExRows[r][c], nullptr);
      if (e != LXW_NO_ERROR) { return e; }
    }
  }
  const QString guide = QString::fromUtf8(
      "Guide: Ports 시트에서 Signal Name = 래퍼 포트 이름, Role/IP Port = IP "
      "포트 이름입니다. 위 5종 중 하나를 Memory Config와 Ports에 복사해 쓰세요. "
      "ROM은 Init File(.hex/.coe)을 같은 폴더에 두면 반대 형식도 자동으로 "
      "만들어집니다.");
  const lxw_error e = writeCell(ws, 6, 0, guide, nullptr);
  (void)wb;
  return e;
}

}  // namespace tpldetail
}  // namespace mem
#endif
