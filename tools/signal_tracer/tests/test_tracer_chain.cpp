#include <gtest/gtest.h>
#include <cstdio>
#include <string>
#include <vector>
#include "TestUtil.h"
#include "TestGraphs.h"
#include "DemoGraph.h"
#include "../core/tracer/SignalTracer.h"

using namespace sig;

TEST(Tracer, AliasWireChain) {
  DesignGraph g = demo::buildDemoGraph();
  TraceResult r = traceSignal(g, "dbg_cnt");
  EXPECT_EQ(r.wires,
            std::vector<std::string>({"dbg_cnt", "dbg_cnt_q"}));
  EXPECT_EQ(r.sliceText, "[7:0]");
  EXPECT_EQ(r.width, 8);
  ASSERT_EQ(r.drivers.size(), 1u);
  EXPECT_EQ(r.drivers[0].topNet, "dbg_cnt_q");
  ASSERT_EQ(r.loads.size(), 2u);
  EXPECT_EQ(r.loads[1].slice, "[7:4]");
  EXPECT_EQ(r.loads[1].width, 4);
  EXPECT_EQ(r.loads[1].note, "비트 슬라이스");
  EXPECT_EQ(r.topOuts.size(), 1u);
  EXPECT_TRUE(r.warnings.empty());
}

TEST(Tracer, NotFoundAndBadSyntax) {
  DesignGraph g = demo::buildDemoGraph();
  TraceResult miss = traceSignal(g, "no_such_net");
  EXPECT_FALSE(miss.found);
  ASSERT_FALSE(miss.warnings.empty());
  EXPECT_NE(miss.warnings[0].find("찾지 못함"), std::string::npos);
  TraceResult bad = traceSignal(g, "irq_pending[3:0");
  EXPECT_FALSE(bad.ok);
  EXPECT_NE(bad.warnings[0].find("형식 오류"), std::string::npos);
  TraceResult rev = traceSignal(g, "irq_pending[0:3]");
  EXPECT_FALSE(rev.ok);
}

TEST(Tracer, LargeGraphBatchPerformance) {
  DesignGraph g = testutil::largeGraph(200, 4);
  std::vector<std::string> sigs;
  for (int i = 0; i < 200; ++i) {
    sigs.push_back("bus_" + std::to_string(i));
  }
  BatchResult b = traceSignals(g, sigs);
  ASSERT_EQ(b.results.size(), 200u);
  EXPECT_EQ(b.results[0].drivers.size(), 1u);
  EXPECT_EQ(b.results[0].loads.size(), 4u);
  EXPECT_EQ(b.results[199].loads.size(), 4u);
  EXPECT_TRUE(b.results[199].warnings.empty());
  EXPECT_GE(b.indexBuildMs, 0.0);
  EXPECT_GE(b.traceMs, 0.0);
  EXPECT_LT(b.totalMs(), 200.0);
  std::printf("[PERF] nets=200 x loads=4, signals=200: index=%.3f ms, "
              "trace=%.3f ms, total=%.3f ms\n",
              b.indexBuildMs, b.traceMs, b.totalMs());
}
