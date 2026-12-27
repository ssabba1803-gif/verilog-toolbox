#include <gtest/gtest.h>
#include <string>
#include "TestUtil.h"
#include "adapter/GraphFromHierarchy.h"
#include "tracer/SignalTracer.h"
#include "api/HierarchyExtractor.h"

namespace {

hv::HierarchyResult extractCase() {
  hv::ScanConfig cfg;
  cfg.inputs = {std::string(ST_CASES_DIR) + "/sig_case"};
  return hv::extractHierarchy(cfg);
}

bool hasNode(const std::vector<sig::TraceNode>& nodes,
             const std::string& instance, const std::string& port,
             const std::string& slice) {
  for (const sig::TraceNode& n : nodes) {
    if (n.instance == instance && n.port == port && n.slice == slice) {
      return true;
    }
  }
  return false;
}

bool hasWarning(const sig::TraceResult& r, const std::string& part) {
  for (const std::string& w : r.warnings) {
    if (w.find(part) != std::string::npos) { return true; }
  }
  return false;
}

}  // namespace

TEST(Adapter, TraceIrqPending) {
  const sig::DesignGraph g = sig::graphFromHierarchy(extractCase());
  const sig::TraceResult r = sig::traceSignal(g, "irq_pending");
  EXPECT_TRUE(r.ok);
  EXPECT_TRUE(r.found);
  EXPECT_EQ(r.netWidth, 4);
  ASSERT_EQ(r.drivers.size(), 1u);
  EXPECT_EQ(r.drivers[0].instance, "top.u_mid.u_leaf");
  EXPECT_EQ(r.drivers[0].module, "leaf");
  EXPECT_EQ(r.drivers[0].port, "o_y");
  EXPECT_EQ(r.drivers[0].file, "leaf.sv");
  EXPECT_EQ(r.topIns.size(), 1u);
  EXPECT_EQ(r.topOuts.size(), 1u);
  EXPECT_EQ(r.topOuts[0].port, "irq_mon");
  EXPECT_TRUE(hasNode(r.loads, "top.u_dma", "i_irq", "[0]"));
  EXPECT_TRUE(r.warnings.empty());
  for (const sig::TraceNode& n : r.loads) {
    if (n.port == "i_irq") {
      EXPECT_FALSE(n.fullBus);
      EXPECT_EQ(n.width, 1);
      EXPECT_EQ(n.note, "비트 슬라이스");
    }
  }
}

TEST(Adapter, TraceIrqPendingBit) {
  const sig::DesignGraph g = sig::graphFromHierarchy(extractCase());
  const sig::TraceResult r = sig::traceSignal(g, "irq_pending[0]");
  EXPECT_TRUE(r.ok && r.found);
  EXPECT_EQ(r.width, 1);
  EXPECT_EQ(r.sliceText, "[0]");
  EXPECT_EQ(r.drivers.size(), 1u);
  EXPECT_TRUE(r.drivers[0].fullBus);
}

TEST(Adapter, TraceDbgNoDriver) {
  const sig::DesignGraph g = sig::graphFromHierarchy(extractCase());
  const sig::TraceResult r = sig::traceSignal(g, "dbg_cnt");
  EXPECT_TRUE(r.found);
  EXPECT_TRUE(r.drivers.empty());
  EXPECT_TRUE(hasWarning(r, "Driver 0건"));
  EXPECT_TRUE(hasNode(r.loads, "top.u_dma", "i_dbg", "[3:2]"));
  EXPECT_GE(r.wires.size(), 2u);
}

