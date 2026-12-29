#include <string>
#include <vector>
#include "TopLinkConcat.h"
#include "ToolboxMeta.h"

namespace vpe {
namespace topconcat {
namespace {
std::string bitsText(int hi, int lo) {
  if (lo < 0) { return ""; }
  if (hi == lo) { return "[" + std::to_string(hi) + "]"; }
  return "[" + std::to_string(hi) + ":" + std::to_string(lo) + "]";
}

void addIssue(std::vector<Issue>& issues, const ParsedItem& it) {
  if (it.warning.empty()) { return; }
  issues.push_back({it.warning, it.hint});
}
}  // namespace

void buildConcat(const std::string& raw, const std::string& portName,
                 int portWidth, const DeclMap& decls,
                 std::vector<TopConcatItem>& items,
                 std::vector<Issue>& issues) {
  items.clear();
  if (!hasBalancedBraces(raw)) {
    issues.push_back({"연접 중괄호 짝이 맞지 않아 분해하지 않음: " + raw,
                      "연접 표기를 확인하세요"});
    return;
  }
  const std::vector<std::string> parts = splitItems(raw);
  int cursor = portWidth;
  int sum = 0;
  bool allKnown = true;
  bool broken = false;
  for (const std::string& part : parts) {
    const ParsedItem p = parseItem(part, decls);
    addIssue(issues, p);
    TopConcatItem row;
    row.portName = portName;
    row.netName = p.name;
    row.netBits = p.netBits;
    row.bitSource = p.source;
    row.type = p.type;
    const bool usable =
        !broken && p.kind != "skip" && p.widthKnown && p.width > 0;
    if (usable) {
      row.portBits = bitsText(cursor - 1, cursor - p.width);
      cursor -= p.width;
      sum += p.width;
    } else if (!broken) {
      // 처음 막힌 항목에 포트가 '분해 불가'임을 표시한다.
      row.portBits = toolbox::kConcatUndecomposable;
      broken = true;
      allKnown = false;
    }
    items.push_back(row);
  }
  if (allKnown && sum != portWidth) {
    issues.push_back({"포트 " + portName + " " + std::to_string(portWidth) +
                      "비트 vs 연접 " + std::to_string(sum) + "비트 불일치",
                      "연접 항목의 비트 폭 합을 포트 폭에 맞추세요"});
  }
}

}  // namespace topconcat
}  // namespace vpe
