#include "LayoutInternal.h"
#include "Theme.h"

namespace sig {
namespace {

// 요약표 열 경계 (x 30~690, 폭 660).
constexpr double kColX[6] = {30, 86, 264, 396, 520, 690};
constexpr double kRowH = 24;

void drawRow(LayoutPlan& plan, const RowItem& row, int index, double y) {
  if (index % 2 == 1) {
    plan.addRect(30, y, 660, kRowH, 0, theme::kRowAlt, "", 0);
  }
  const std::string vals[5] = {row.kind, row.instance, row.portSlice,
                               row.fileLine, row.note};
  for (int c = 0; c < 5; ++c) {
    bool first = c == 0;
    std::string color = first ? row.color
                              : (c == 3 ? theme::kMuted : theme::kText);
    plan.addText(kColX[c] + 7, y, kColX[c + 1] - kColX[c] - 10, kRowH,
                 vals[c], 9, first, color);
  }
}

}  // namespace

// 하단 요약표: 구분 | 인스턴스 / 계층 | 포트명 (슬라이스) | 파일 : 줄 | 비고
void buildTable(LayoutPlan& plan, const SlideSpec& spec) {
  std::vector<RowItem> rows = buildRows(spec.result);
  plan.addText(30, 330, 400, 16, "연결 상세 요약 (자동 추출)", 11, true,
               theme::kText);
  plan.addRect(30, 352, 660, kRowH, 0, theme::kAccent, "", 0);
  const char* heads[5] = {"구분", "인스턴스 / 계층", "포트명 (슬라이스)",
                          "파일 : 줄", "비고"};
  for (int c = 0; c < 5; ++c) {
    plan.addText(kColX[c] + 7, 352, kColX[c + 1] - kColX[c] - 10, kRowH,
                 heads[c], 9, true, theme::kWhite);
  }
  if (rows.empty()) {
    rows.push_back(RowItem{"—", "연결 없음", "—", "—", "Driver/Load 0건",
                           theme::kMuted});
  }
  bool overflow = rows.size() > 5;
  size_t shown = overflow ? 4 : rows.size();
  double y = 376;
  for (size_t i = 0; i < shown; ++i) {
    drawRow(plan, rows[i], static_cast<int>(i), y);
    y += kRowH;
  }
  if (overflow) {
    RowItem more;
    more.kind = "…";
    more.instance = "외 " + std::to_string(rows.size() - shown) +
                    "건 더 (총 " + std::to_string(rows.size()) + "건)";
    more.color = theme::kMuted;
    drawRow(plan, more, static_cast<int>(shown), y);
  }
}

}  // namespace sig
