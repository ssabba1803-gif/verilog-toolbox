#include <gtest/gtest.h>
#include "TestUtil.h"
#include "DemoGraph.h"
#include "../core/tracer/SignalTracer.h"

using namespace sig;

namespace {
bool contains(const LRect& r, const LText& t) {
  const double cx = t.x + t.w / 2.0;
  const double cy = t.y + t.h / 2.0;
  return cx >= r.x - 0.01 && cx <= r.x + r.w + 0.01 &&
         cy >= r.y - 0.01 && cy <= r.y + r.h + 0.01;
}
const LRect* boxOf(const LayoutPlan& plan, const LText& t) {
  const LRect* best = nullptr;
  double bestArea = 1e18;
  for (const LItem& it : plan.items) {
    if (it.kind != LKind::Rect || it.rect.h < 40) { continue; }
    if (!contains(it.rect, t)) { continue; }
    const double area = it.rect.w * it.rect.h;
    if (area < bestArea) { bestArea = area; best = &it.rect; }
  }
  return best;
}
bool overlaps(const LText& a, const LText& b) {
  return a.x < b.x + b.w - 0.01 && b.x < a.x + a.w - 0.01 &&
         a.y < b.y + b.h - 0.01 && b.y < a.y + a.h - 0.01;
}
}  // namespace

TEST(Layout, InAndOutLabelsSitAtArrowHeight) {
  DesignGraph g = demo::buildDemoGraph();
  for (const char* s : {"irq_pending", "bus_err", "dbg_cnt"}) {
    LayoutPlan plan = buildLayout(testutil::specOf(traceSignal(g, s)));
    int checked = 0;
    for (const LItem& it : plan.items) {
      if (it.kind != LKind::Text) { continue; }
      const bool outLab = it.text.text.rfind("out: ", 0) == 0;
      const bool inLab = it.text.text.rfind("in: ", 0) == 0;
      if (!outLab && !inLab) { continue; }
      const LRect* b = boxOf(plan, it.text);
      ASSERT_NE(b, nullptr) << s << " " << it.text.text;
      const double cy = b->y + b->h / 2.0;
      EXPECT_NEAR(it.text.y + it.text.h / 2.0, cy, 0.01)
          << s << " " << it.text.text;
      if (outLab) {
        EXPECT_EQ(it.text.align, LAlign::Right);
        EXPECT_NEAR(it.text.x + it.text.w, b->x + b->w - 10, 0.01)
            << s << " " << it.text.text;
      } else if (b->x < 300) {
        EXPECT_EQ(it.text.align, LAlign::Right);
        EXPECT_NEAR(it.text.x + it.text.w, b->x + b->w - 10, 0.01);
      } else {
        EXPECT_EQ(it.text.align, LAlign::Left);
        EXPECT_NEAR(it.text.x, b->x + 10, 0.01)
            << s << " " << it.text.text;
      }
      for (const LItem& other : plan.items) {
        if (other.kind != LKind::Text || &other == &it) { continue; }
        if (!contains(*b, other.text)) { continue; }
        EXPECT_FALSE(overlaps(it.text, other.text))
            << s << " " << it.text.text << " vs " << other.text.text;
      }
      ++checked;
    }
    EXPECT_GT(checked, 0) << s;
  }
}
