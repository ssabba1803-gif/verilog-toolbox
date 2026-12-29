#include <algorithm>
#include "BlockDiagramInternal.h"

namespace vpe {
namespace bd {
namespace {
double titleFont(double len) {
  if (len <= 16.0) { return 20.0; }
  return std::max(11.0, 20.0 - (len - 16.0) * 0.55);
}
}  // namespace

// 흰 4:3 캔버스만 남긴다(상단 네이비 헤더 바 없음).
void appendBackdrop(std::string& o) {
  o += "<rect x=\"0\" y=\"0\" width=\"720\" height=\"540\" rx=\"14\" "
       "fill=\"#FFFFFF\"/>\n";
}

// 모듈 도형 안쪽 윗부분: 인스턴스명(크고 진하게) + 아래 작게 모듈명.
// Top 미연동(단일 파일)이면 모듈명을 크게 표기한다.
void appendBox(std::string& o, const ModuleInfo& m,
               const std::string& inst) {
  o += "<rect x=\"240\" y=\"24\" width=\"240\" height=\"416\" rx=\"12\" "
       "fill=\"#F8FAFC\" stroke=\"#334155\" stroke-width=\"2.5\"/>\n";
  const std::string title = cutText(inst.empty() ? m.name : inst, 24);
  text(o, 360, 52, "middle", titleFont(static_cast<double>(title.size())),
       "#0F172A", true, title);
  if (!inst.empty()) {
    text(o, 360, 71, "middle", 11, "#64748B", false, cutText(m.name, 30));
  }
  o += "<line x1=\"258\" y1=\"82\" x2=\"462\" y2=\"82\" "
       "stroke=\"#E2E8F0\" stroke-width=\"1\"/>\n";
  if (m.ports.empty()) {
    text(o, 360, 252, "middle", 13, "#64748B", false, "No ports");
  }
}

}  // namespace bd
}  // namespace vpe
