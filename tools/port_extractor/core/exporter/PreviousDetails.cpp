#include "PreviousInternal.h"
#ifdef VPE_HAS_OPENXLSX
#include <cstdint>
#include <string>
#include <vector>
namespace vpe {
namespace xlsdetail {
void readDetails(OpenXLSX::XLDocument& doc, std::vector<DetailRow>& out,
                 std::string& error) {
  auto wb = doc.workbook();
  if (!wb.sheetExists("Details")) { return; }
  auto ws = wb.worksheet("Details");
  uint32_t last = ws.rowCount();
  if (last > kPreviousReadRowCap) {
    error = rowCapError("Details", last);
    return;
  }
  for (auto& row : ws.rows()) {
    if (row.rowNumber() < 2) { continue; }
    const auto texts = sheetRowTexts(row, 13);
    DetailRow d;
    d.moduleName = cellTextAt(texts, 1);
    d.name = cellTextAt(texts, 6);
    d.comment = cellTextAt(texts, 13);
    if (d.name.empty()) { continue; }
    out.push_back(d);
  }
}
DetailIndex indexDetails(const std::vector<DetailRow>& rows) {
  DetailIndex index;
  for (size_t i = 0; i < rows.size(); ++i) {
    index.byName[rows[i].name].push_back(i);
  }
  return index;
}
std::string moduleFor(const std::vector<DetailRow>& rows,
                      const DetailIndex& index,
                      const std::string& sheet, const std::string& name) {
  if (sheet.rfind("Ports_", 0) == 0) { return sheet.substr(6); }
  auto it = index.byName.find(name);
  if (it == index.byName.end()) { return ""; }
  return rows[it->second.front()].moduleName;
}
std::string moduleFor(const std::vector<DetailRow>& rows,
                      const std::string& sheet, const std::string& name) {
  if (sheet.rfind("Ports_", 0) == 0) { return sheet.substr(6); }
  for (const DetailRow& d : rows) {
    if (d.name == name) { return d.moduleName; }
  }
  return "";
}
std::string commentFor(const std::vector<DetailRow>& rows,
                       const std::string& module, const std::string& name) {
  for (const DetailRow& d : rows) {
    if (d.name != name) { continue; }
    if (!module.empty() && d.moduleName != module) { continue; }
    return d.comment;
  }
  return "";
}
std::string commentFor(const std::vector<DetailRow>& rows,
                       const DetailIndex& index,
                       const std::string& module, const std::string& name) {
  auto it = index.byName.find(name);
  if (it == index.byName.end()) { return ""; }
  for (size_t row : it->second) {
    if (!module.empty() && rows[row].moduleName != module) { continue; }
    return rows[row].comment;
  }
  return "";
}
}  // namespace xlsdetail
}  // namespace vpe
#endif
