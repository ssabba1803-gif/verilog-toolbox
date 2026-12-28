#include "ExcelSheets.h"
#include <cstdint>
#include <string>
#include <vector>

#ifdef VPE_HAS_XLSXWRITER
namespace vpe {
namespace {
struct ConcatRowOut {
  std::string port;
  std::string portBits;
  std::string topNet;
  std::string netBits;
  std::string source;
  std::string type;
};

void collectRows(const ExcelBook& book, std::vector<ConcatRowOut>& out) {
  for (const ModuleInfo& m : book.modules) {
    for (const PortInfo& p : m.ports) {
      for (const TopConcatItem& it : p.concatItems) {
        out.push_back({it.portName, it.portBits, it.netName, it.netBits,
                       it.bitSource, it.type});
      }
    }
  }
}
}  // namespace

bool hasConcatRows(const ExcelBook& book) {
  for (const ModuleInfo& m : book.modules) {
    for (const PortInfo& p : m.ports) {
      if (!p.concatItems.empty()) { return true; }
    }
  }
  return false;
}

lxw_error writeConcatSheet(lxw_workbook* wb, const ExcelBook& book) {
  if (!hasConcatRows(book)) { return LXW_NO_ERROR; }
  lxw_worksheet* ws = workbook_add_worksheet(wb, "연접 분해");
  if (ws == nullptr) { return LXW_ERROR_PARAMETER_VALIDATION; }
  lxw_format* bold = workbook_add_format(wb);
  if (bold == nullptr) { return LXW_ERROR_MEMORY_MALLOC_FAILED; }
  format_set_bold(bold);
  const char* headers[6] = {"Port", "Port Bits", "Top Net", "Net Bits",
                            "비트 출처", "Type"};
  for (int c = 0; c < 6; ++c) {
    lxw_error err = worksheet_write_string(ws, 0,
        static_cast<lxw_col_t>(c), headers[c], bold);
    if (err != LXW_NO_ERROR) { return err; }
  }
  std::vector<ConcatRowOut> rows;
  collectRows(book, rows);
  for (size_t i = 0; i < rows.size(); ++i) {
    const uint32_t r = static_cast<uint32_t>(i) + 1;
    const ConcatRowOut& x = rows[i];
    const std::string* cols[6] = {&x.port, &x.portBits, &x.topNet,
                                  &x.netBits, &x.source, &x.type};
    for (int c = 0; c < 6; ++c) {
      lxw_error err = worksheet_write_string(ws, r,
          static_cast<lxw_col_t>(c), cols[c]->c_str(), nullptr);
      if (err != LXW_NO_ERROR) { return err; }
    }
  }
  lxw_error err = worksheet_autofilter(ws, 0, 0,
      static_cast<uint32_t>(rows.size()), 5);
  if (err != LXW_NO_ERROR) { return err; }
  worksheet_freeze_panes(ws, 1, 0);
  const double widths[6] = {12, 14, 18, 14, 14, 10};
  for (int c = 0; c < 6 && err == LXW_NO_ERROR; ++c) {
    err = worksheet_set_column(ws, static_cast<lxw_col_t>(c),
                               static_cast<lxw_col_t>(c), widths[c], nullptr);
  }
  return err;
}
}  // namespace vpe
#endif
