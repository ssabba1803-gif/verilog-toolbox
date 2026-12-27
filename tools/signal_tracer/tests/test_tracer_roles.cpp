#include <gtest/gtest.h>
#include <string>
#include "TestUtil.h"
#include "DemoGraph.h"
#include "../core/tracer/SignalTracer.h"

using namespace sig;

TEST(Tracer, TopInputToSubLoads) {
  DesignGraph g = demo::buildDemoGraph();
  TraceResult r = traceSignal(g, "rst_n");
  ASSERT_TRUE(r.found);
  EXPECT_TRUE(r.drivers.empty());
  EXPECT_TRUE(r.warnings.empty());
  EXPECT_EQ(r.sliceText, "");
  ASSERT_EQ(r.topIns.size(), 1u);
  EXPECT_EQ(r.topIns[0].instance, "chip_top");
  EXPECT_EQ(r.topIns[0].port, "rst_n");
  EXPECT_EQ(r.topIns[0].note, "외부 입력");
  EXPECT_EQ(r.topIns[0].slice, "");
  ASSERT_EQ(r.loads.size(), 2u);
  EXPECT_EQ(r.loads[0].note, "전체 버스");
}

TEST(Tracer, SubToTopOutputAndMultiDriver) {
  DesignGraph g = demo::buildDemoGraph();
  TraceResult r = traceSignal(g, "bus_err");
  ASSERT_EQ(r.drivers.size(), 2u);
  ASSERT_EQ(r.loads.size(), 1u);
  ASSERT_EQ(r.topOuts.size(), 1u);
  EXPECT_EQ(r.topOuts[0].port, "bus_err_pad");
  EXPECT_EQ(r.topOuts[0].line, 268);
  ASSERT_EQ(r.warnings.size(), 1u);
  EXPECT_NE(r.warnings[0].find("Driver 2건"), std::string::npos);
  EXPECT_NE(r.warnings[0].find("다중 구동"), std::string::npos);
}

TEST(Tracer, DriverZeroWarning) {
  DesignGraph g = demo::buildDemoGraph();
  TraceResult r = traceSignal(g, "spare_net");
  EXPECT_TRUE(r.found);
  EXPECT_TRUE(r.drivers.empty());
  EXPECT_TRUE(r.topIns.empty());
  ASSERT_EQ(r.loads.size(), 1u);
  ASSERT_EQ(r.warnings.size(), 1u);
  EXPECT_NE(r.warnings[0].find("Driver 0건"), std::string::npos);
}
