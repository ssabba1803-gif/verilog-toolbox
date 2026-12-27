#include <gtest/gtest.h>
#include <algorithm>
#include <string>
#include <vector>
#include <QTemporaryDir>
#include "r6_fixture.h"
#include "TestUtil.h"
#include "adapter/GraphFromHierarchy.h"
#include "tracer/SignalQuery.h"
#include "tracer/SignalTracer.h"

using namespace sig;

TEST(TracerCornerR6B, QueryKeepsHierIndexAndEscapedBrackets) {
  const SignalQuery gen = parseSignalQuery("g[0].u_l.data");
  EXPECT_TRUE(gen.ok);
  EXPECT_EQ(gen.name, "g[0].u_l.data");
  EXPECT_FALSE(gen.slice.present);
  const SignalQuery bit = parseSignalQuery("g[0].u_l.data[3:0]");
  EXPECT_TRUE(bit.ok);
  EXPECT_EQ(bit.name, "g[0].u_l.data");
  EXPECT_EQ(bit.slice.msb, 3);
  EXPECT_EQ(bit.slice.lsb, 0);
  const SignalQuery esc = parseSignalQuery("\\sig[0]");
  EXPECT_TRUE(esc.ok);
  EXPECT_EQ(esc.name, "\\sig[0]");
  EXPECT_FALSE(esc.slice.present);
  const SignalQuery escSlice = parseSignalQuery("\\sig[0] [3:0]");
  EXPECT_TRUE(escSlice.ok);
  EXPECT_EQ(escSlice.name, "\\sig[0]");
  EXPECT_EQ(escSlice.slice.msb, 3);
  EXPECT_TRUE(parseSignalQuery("irq_pending[3:0]").ok);
  EXPECT_FALSE(parseSignalQuery("bus[").ok);
  EXPECT_FALSE(parseSignalQuery("irq[3:0]junk").ok);
  EXPECT_FALSE(parseSignalQuery("a[0:3]").ok);
}

TEST(TracerCornerR6B, TracesGenerateAndEscapedNets) {
  QTemporaryDir tmp;
  ASSERT_TRUE(r6st::writeFile(tmp.path(), "leaf.sv", r6st::leafSrc()));
  ASSERT_TRUE(r6st::writeFile(tmp.path(), "top.sv", r6st::topSrc()));
  const hv::HierarchyResult hr = r6st::extract(tmp.path(), "top");
  ASSERT_TRUE(hr.ok);
  const DesignGraph g = graphFromHierarchy(hr);
  const std::vector<std::string> names = listSignalNames(g);
  const char* genNet = "g[0].u_l.internal_sig";
  EXPECT_NE(std::find(names.begin(), names.end(), genNet), names.end());
  const TraceResult gen = traceSignal(g, genNet);
  EXPECT_TRUE(gen.ok);
  EXPECT_TRUE(gen.found);
  const TraceResult genSlice = traceSignal(g, "g[1].u_l.internal_sig[0]");
  EXPECT_TRUE(genSlice.ok);
  EXPECT_TRUE(genSlice.found);
  const TraceResult esc = traceSignal(g, "\\sig[0]");
  EXPECT_TRUE(esc.ok);
  EXPECT_TRUE(esc.found);
  const TraceResult escWide = traceSignal(g, "\\u_e[0] .internal_sig");
  EXPECT_TRUE(escWide.ok);
  EXPECT_TRUE(escWide.found);
}
