#include <gtest/gtest.h>
#include <algorithm>
#include <string>
#include "TestUtil.h"
#include "adapter/GraphFromHierarchy.h"
#include "tracer/SignalQuery.h"
#include "tracer/SignalTracer.h"
#include "api/HierarchyExtractor.h"

namespace {

hv::HierarchyResult extractCase() {
  hv::ScanConfig cfg;
  cfg.inputs = {std::string(ST_CASES_DIR) + "/sig_case"};
  return hv::extractHierarchy(cfg);
}

bool hasWarning(const sig::TraceResult& r, const std::string& part) {
  for (const std::string& w : r.warnings) {
    if (w.find(part) != std::string::npos) { return true; }
  }
  return false;
}

}  // namespace

TEST(Adapter, GraphFromHierarchy) {
  const hv::HierarchyResult hr = extractCase();
  ASSERT_TRUE(hr.ok);
  const sig::DesignGraph g = sig::graphFromHierarchy(hr);
  EXPECT_EQ(g.topName, "top");
  EXPECT_EQ(g.instances.size(), hr.nodes.size());
  EXPECT_FALSE(g.nets.empty());
  EXPECT_FALSE(g.endpoints.empty());
  EXPECT_FALSE(g.aliases.empty());
  const auto names = sig::listSignalNames(g);
  EXPECT_NE(std::find(names.begin(), names.end(), "irq_pending"), names.end());
  EXPECT_NE(std::find(names.begin(), names.end(), "dbg_cnt_q"), names.end());
  EXPECT_TRUE(g.instances.front().isTop);
}

TEST(Adapter, TraceErrors) {
  const sig::DesignGraph g = sig::graphFromHierarchy(extractCase());
  const sig::TraceResult miss = sig::traceSignal(g, "no_such_net");
  EXPECT_FALSE(miss.found);
  EXPECT_TRUE(hasWarning(miss, "신호를 찾지 못함"));
  const sig::TraceResult bad = sig::traceSignal(g, "bus[");
  EXPECT_FALSE(bad.ok);
  EXPECT_TRUE(hasWarning(bad, "신호 형식 오류"));
}
