#include <gtest/gtest.h>
#include <string>
#include <vector>
#include "TestUtil.h"
#include "DemoGraph.h"
#include "../core/tracer/SignalTracer.h"

using namespace sig;

TEST(Tracer, IrqPendingExample) {
  DesignGraph g = demo::buildDemoGraph();
  TraceResult r = traceSignal(g, "irq_pending");
  ASSERT_TRUE(r.ok);
  ASSERT_TRUE(r.found);
  EXPECT_EQ(r.signal, "irq_pending");
  EXPECT_EQ(r.sliceText, "[3:0]");
  EXPECT_EQ(r.width, 4);
  EXPECT_EQ(r.netWidth, 4);
  ASSERT_EQ(r.drivers.size(), 1u);
  EXPECT_EQ(r.drivers[0].instance, "chip_top.u_apb_reg");
  EXPECT_EQ(r.drivers[0].port, "o_irq_vec");
  EXPECT_EQ(r.drivers[0].slice, "[3:0]");
  EXPECT_EQ(r.drivers[0].file, "apb_reg_slave.v");
  EXPECT_EQ(r.drivers[0].line, 118);
  EXPECT_TRUE(r.drivers[0].fullBus);
  EXPECT_EQ(r.drivers[0].note, "출력 구동");
  ASSERT_EQ(r.loads.size(), 2u);
  EXPECT_EQ(r.loads[0].instance, "chip_top.u_intr_ctrl");
  EXPECT_EQ(r.loads[0].note, "전체 버스");
  EXPECT_TRUE(r.loads[0].fullBus);
  EXPECT_EQ(r.loads[1].instance, "chip_top.u_dma_ch0");
  EXPECT_EQ(r.loads[1].port, "i_err_flag");
  EXPECT_EQ(r.loads[1].slice, "[0]");
  EXPECT_EQ(r.loads[1].width, 1);
  EXPECT_FALSE(r.loads[1].fullBus);
  EXPECT_EQ(r.loads[1].note, "비트 슬라이스");
  ASSERT_EQ(r.topOuts.size(), 1u);
  EXPECT_EQ(r.topOuts[0].instance, "chip_top");
  EXPECT_EQ(r.topOuts[0].port, "o_irq_mon");
  EXPECT_EQ(r.topOuts[0].line, 204);
  EXPECT_EQ(r.topOuts[0].note, "외부 출력");
  EXPECT_TRUE(r.topIns.empty());
  EXPECT_EQ(r.wires, std::vector<std::string>({"irq_pending"}));
  EXPECT_TRUE(r.warnings.empty());
  EXPECT_GE(r.elapsedMs, 0.0);
}

TEST(Tracer, SliceQueryFiltersByBits) {
  DesignGraph g = demo::buildDemoGraph();
  TraceResult bit0 = traceSignal(g, "irq_pending[0]");
  EXPECT_EQ(bit0.width, 1);
  EXPECT_EQ(bit0.sliceText, "[0]");
  EXPECT_EQ(bit0.drivers.size(), 1u);
  EXPECT_EQ(bit0.loads.size(), 2u);
  EXPECT_TRUE(bit0.loads[0].fullBus);
  TraceResult hi = traceSignal(g, "irq_pending[3:2]");
  EXPECT_EQ(hi.width, 2);
  EXPECT_EQ(hi.sliceText, "[3:2]");
  ASSERT_EQ(hi.loads.size(), 1u);
  EXPECT_EQ(hi.loads[0].port, "i_src");
}
