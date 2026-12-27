#include <gtest/gtest.h>
#include <algorithm>
#include <string>
#include "TestUtil.h"
#include "LayoutCheck.h"
#include "DemoGraph.h"
#include "../core/tracer/SignalTracer.h"
#include "../core/exporter/TextMetrics.h"

using namespace sig;

TEST(Layout, AllItemsInsideCanvasAndFitted) {
  DesignGraph g = demo::buildDemoGraph();
  const char* sigs[] = {"irq_pending", "rst_n", "bus_err", "dbg_cnt",
                        "spare_net", "missing"};
  for (const char* s : sigs) {
    LayoutPlan plan = buildLayout(testutil::specOf(traceSignal(g, s)));
    EXPECT_FALSE(plan.items.empty());
    for (const LItem& it : plan.items) {
      if (it.kind == LKind::Rect) {
        EXPECT_TRUE(layoutcheck::rectInside(it.rect)) << s;
      }
      if (it.kind == LKind::Text) {
        EXPECT_TRUE(layoutcheck::textInside(it.text)) << s;
        std::string fit = fitText(it.text.text, it.text.w - 1,
                                  it.text.size, it.text.bold);
        double w = textWidth(fit, it.text.size, it.text.bold);
        EXPECT_LE(w, std::max(it.text.w, 20.0)) << s << " " << fit;
      }
      if (it.kind == LKind::Line) {
        EXPECT_TRUE(layoutcheck::lineInside(it.line)) << s;
      }
    }
  }
}

TEST(Layout, HeaderAndPanelRegionsSeparated) {
  DesignGraph g = demo::buildDemoGraph();
  LayoutPlan plan =
      buildLayout(testutil::specOf(traceSignal(g, "irq_pending")));
  for (const LItem& it : plan.items) {
    if (it.kind == LKind::Rect && it.rect.y < 86 && it.rect.h > 0 &&
        it.rect.h < 300) {
      EXPECT_LE(it.rect.y + it.rect.h, 86.1);
    }
    if (it.kind == LKind::Text && it.text.y < 86) {
      EXPECT_LE(it.text.y + it.text.h, 86.1) << it.text.text;
    }
  }
  EXPECT_TRUE(layoutcheck::hasText(plan, "신호 연결도: irq_pending [3:0]"));
  EXPECT_TRUE(layoutcheck::hasText(plan, "전체 버스"));
  EXPECT_TRUE(layoutcheck::hasText(plan, "비트 슬라이스"));
}
