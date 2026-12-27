#include <gtest/gtest.h>
#include <string>
#include "DemoGraph.h"
#include "TestUtil.h"
#include "../core/tracer/SignalTracer.h"

using namespace sig;

TEST(TracerCornerR6, HugeSliceNumberIsRejectedNotCrash) {
  DesignGraph g = demo::buildDemoGraph();
  const TraceResult r = traceSignal(g, "irq_pending[99999999999999999999]");
  EXPECT_FALSE(r.ok);
  ASSERT_FALSE(r.warnings.empty());
  EXPECT_NE(r.warnings[0].find("형식 오류"), std::string::npos);
}

TEST(TracerCornerR6, SingleBitBoundaryAndOutOfRangeWarning) {
  DesignGraph g = demo::buildDemoGraph();
  const TraceResult ok = traceSignal(g, "irq_pending[3:3]");
  EXPECT_TRUE(ok.ok);
  EXPECT_EQ(ok.width, 1);
  EXPECT_TRUE(ok.warnings.empty());
  const TraceResult far = traceSignal(g, "irq_pending[31:31]");
  EXPECT_TRUE(far.ok);
  EXPECT_TRUE(far.found);
  bool rangeWarned = false;
  for (const std::string& w : far.warnings) {
    if (w.find("넘습니다") != std::string::npos) { rangeWarned = true; }
  }
  EXPECT_TRUE(rangeWarned);
}

TEST(TracerCornerR6, AliasCycleDoesNotLoopForever) {
  DesignGraph g;
  g.topName = "t";
  g.nets = {{"a", 1, "wire", "t.v", 1}, {"b", 1, "wire", "t.v", 2}};
  g.aliases = {{"a", "b", "assign", "t.v", 3},
               {"b", "a", "assign", "t.v", 4}};
  const TraceResult r = traceSignal(g, "a");
  EXPECT_EQ(r.wires, std::vector<std::string>({"a", "b"}));
}
