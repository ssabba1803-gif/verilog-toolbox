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

TEST(Layout, OnlyDiagramAndTableNoHeaderFooter) {
  DesignGraph g = demo::buildDemoGraph();
  LayoutPlan plan =
      buildLayout(testutil::specOf(traceSignal(g, "irq_pending")));
  EXPECT_TRUE(layoutcheck::hasText(plan, "Top Hierarchy View"));
  EXPECT_TRUE(layoutcheck::hasText(plan, "연결 상세 요약"));
  EXPECT_TRUE(layoutcheck::hasText(plan, "전체 버스"));
  EXPECT_TRUE(layoutcheck::hasText(plan, "비트 슬라이스"));
  EXPECT_FALSE(layoutcheck::hasText(plan, "SIGNAL TRACE"));
  EXPECT_FALSE(layoutcheck::hasText(plan, "신호 연결도"));
  EXPECT_FALSE(layoutcheck::hasText(plan, "슬라이스 · 계층 자동 추적"));
  EXPECT_FALSE(layoutcheck::hasText(plan, "verilog-toolbox · Signal"));
  for (const LItem& it : plan.items) {
    if (it.kind != LKind::Text) { continue; }
    EXPECT_FALSE(it.text.text.size() == 5 &&
                 it.text.text.find('/') != std::string::npos);
  }
}
