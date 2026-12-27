#include <gtest/gtest.h>
#include <string>
#include <vector>
#include "TestUtil.h"
#include "TestFan.h"
#include "LayoutCheck.h"
#include "DemoGraph.h"
#include "../core/tracer/SignalTracer.h"

using namespace sig;

TEST(Layout, ManyLoadsAreCappedAndSummarized) {
  DesignGraph g = testutil::manyLoadsGraph(8);
  TraceResult r = traceSignal(g, "fan_sig");
  LayoutPlan plan = buildLayout(testutil::specOf(r));
  std::vector<LRect> boxes;
  for (const LItem& it : plan.items) {
    if (it.kind != LKind::Rect) { continue; }
    if (it.rect.x < 470 || it.rect.h < 30) { continue; }
    if (it.rect.y < 90 || it.rect.y > 350) { continue; }
    boxes.push_back(it.rect);
  }
  ASSERT_EQ(boxes.size(), 4u);
  for (size_t i = 1; i < boxes.size(); ++i) {
    EXPECT_LE(boxes[i - 1].y + boxes[i - 1].h, boxes[i].y + 0.01);
  }
  EXPECT_TRUE(layoutcheck::hasText(plan, "+4건 더 (요약표)"));
  EXPECT_TRUE(layoutcheck::hasText(plan, "외 5건 더 (총 9건)"));
}

TEST(Layout, GhostBoxesForEmptyColumns) {
  DesignGraph g = demo::buildDemoGraph();
  LayoutPlan spare =
      buildLayout(testutil::specOf(traceSignal(g, "spare_net")));
  EXPECT_TRUE(layoutcheck::hasText(spare, "Driver 없음"));
  EXPECT_TRUE(layoutcheck::hasText(spare, "구동원 미검출"));
  LayoutPlan missing =
      buildLayout(testutil::specOf(traceSignal(g, "missing")));
  EXPECT_TRUE(layoutcheck::hasText(missing, "신호 없음"));
  EXPECT_TRUE(layoutcheck::hasText(missing, "연결된 Load 없음"));
  EXPECT_TRUE(layoutcheck::hasText(missing, "연결 없음"));
}
