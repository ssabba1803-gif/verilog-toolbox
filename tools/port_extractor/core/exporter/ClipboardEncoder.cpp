#include "ClipboardEncoder.h"
#include "FormulaGuard.h"
#include "PortsTable.h"

namespace vpe {
namespace {
std::string cleanCell(const std::string& s) {
  std::string out;
  for (char c : s) {
    const unsigned char u = static_cast<unsigned char>(c);
    if (u < 0x20 || u == 0x7F) { out.push_back(' '); continue; }
    out.push_back(c);
  }
  return out;
}

bool takenRow(const std::vector<int>& rowIndices, size_t i) {
  if (rowIndices.empty()) { return true; }
  for (int idx : rowIndices) {
    if (idx >= 0 && static_cast<size_t>(idx) == i) { return true; }
  }
  return false;
}
}  // namespace

std::string encodePortsTsv(const ModuleInfo& m,
                           const std::vector<int>& rowIndices,
                           bool includeHeader) {
  const auto rows = buildPortsRows(m);
  const bool top = hasTopLinkColumns(rows);  // Top 연동 시 6열로 내보낸다.
  std::string out;
  if (includeHeader) {
    out += top
        ? "Direction\tBit Depth\tSignal Name\tTop Net Name\tTop Type"
          "\tConnected To\t점검\n"
        : "Direction\tBit Depth\tSignal Name\n";
  }
  for (size_t i = 0; i < rows.size(); ++i) {
    if (!takenRow(rowIndices, i)) { continue; }
    const PortsRow& r = rows[i];
    out += guardFormula(cleanCell(r.direction)) + "\t" +
           guardFormula(cleanCell(r.bitDepth)) + "\t" +
           guardFormula(cleanCell(r.name));
    if (top) {
      out += "\t" + guardFormula(cleanCell(r.topNetName)) + "\t" +
             guardFormula(cleanCell(r.topType)) + "\t" +
             guardFormula(cleanCell(r.connectedTo)) + "\t" +
             guardFormula(cleanCell(r.checkNote));
    }
    out += "\n";
  }
  return out;
}
}  // namespace vpe
