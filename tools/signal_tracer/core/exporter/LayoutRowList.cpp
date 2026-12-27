#include "LayoutInternal.h"

namespace sig {
namespace {

RowItem makeRow(const TraceNode& n) {
  RowItem row;
  row.kind = roleTag(n);
  row.instance = n.instance;
  row.portSlice = portSpaced(n);
  row.fileLine = fileLineText(n);
  row.note = n.note;
  row.color = nodeColor(n);
  return row;
}

}  // namespace

// 요약표 행: DRIVER -> TOP IN -> LOAD -> TOP OUT 순.
std::vector<RowItem> buildRows(const TraceResult& r) {
  std::vector<RowItem> rows;
  rows.reserve(r.drivers.size() + r.topIns.size() + r.loads.size() +
               r.topOuts.size());
  for (const auto& n : r.drivers) { rows.push_back(makeRow(n)); }
  for (const auto& n : r.topIns) { rows.push_back(makeRow(n)); }
  for (const auto& n : r.loads) { rows.push_back(makeRow(n)); }
  for (const auto& n : r.topOuts) { rows.push_back(makeRow(n)); }
  return rows;
}

}  // namespace sig
