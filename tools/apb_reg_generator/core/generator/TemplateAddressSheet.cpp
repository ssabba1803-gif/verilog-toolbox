#include <string>
#include "generator/TemplateFormats.h"
#include "types/AddressConstants.h"

#ifdef APB_HAS_XLSXWRITER
namespace apb {

bool writeAddressSheet(lxw_workbook* wb, const TemplateFormats& fmt) {
  lxw_worksheet* ws = workbook_add_worksheet(wb, "Address Map");
  if (ws == nullptr) { return false; }
  const char* headers[] = {"Address", "Bit/Signal", "Initial Value (DEC)",
                           "Initial Value (HEX)", "Read Only",
                           "Access (RW/RO/W1C/RC)", "Reset (비우면 0)"};
  for (int c = 0; c < 7; ++c) {
    worksheet_write_string(ws, 0, static_cast<lxw_col_t>(c), headers[c],
                           fmt.header);
  }
  worksheet_set_column(ws, 0, 0, 10, nullptr);
  worksheet_set_column(ws, 1, 1, 46, nullptr);
  worksheet_set_column(ws, 2, 2, 20, nullptr);
  worksheet_set_column(ws, 3, 3, 20, nullptr);
  worksheet_set_column(ws, 4, 4, 11, nullptr);
  worksheet_set_column(ws, 5, 5, 22, nullptr);
  worksheet_set_column(ws, 6, 6, 18, nullptr);
  worksheet_freeze_panes(ws, 1, 0);
  for (int a = 0; a < kAddressCount; ++a) {
    const lxw_row_t r = static_cast<lxw_row_t>(a + 1);
    worksheet_write_number(ws, r, 0, a, fmt.lockedCenter);
    worksheet_write_blank(ws, r, 1, fmt.unlockedText);
    worksheet_write_number(ws, r, 2, 0, fmt.unlockedDec);
    const std::string row = std::to_string(a + 2);
    const std::string formula =
        "=\"0x\"&RIGHT(\"0\"&DEC2HEX(C" + row + "),2)";
    worksheet_write_formula(ws, r, 3, formula.c_str(), fmt.lockedFormula);
    worksheet_write_string(ws, r, 4, "X", fmt.unlockedText);
    worksheet_write_blank(ws, r, 5, fmt.unlockedText);
    worksheet_write_blank(ws, r, 6, fmt.unlockedText);
  }
  worksheet_protect(ws, nullptr, nullptr);
  return true;
}

}  // namespace apb
#endif
