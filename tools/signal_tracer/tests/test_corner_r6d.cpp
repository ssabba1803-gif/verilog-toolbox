#include <gtest/gtest.h>
#include <string>
#include <QTemporaryDir>
#include "r6_fixture.h"
#include "TestUtil.h"
#include "adapter/GraphFromHierarchy.h"
#include "tracer/SignalTracer.h"

using namespace sig;

namespace {
const char* kTop =
    "module leaf(input logic [7:0] i, output logic [7:0] o);\n"
    "  assign o = i;\nendmodule\n"
    "module top(input logic [7:0] a, output logic [7:0] y);\n"
    "  localparam W = 8;\n"
    "  localparam AW = $clog2(16);\n"
    "  logic [W-1:0] lp_bus;\n"
    "  logic [AW-1:0] addr;\n"
    "  logic [3:0][7:0] packed2d;\n"
    "  logic [7:0] unpacked_arr [0:3];\n"
    "  assign lp_bus = a;\n"
    "  assign addr = 4'h0;\n"
    "  assign packed2d = {4{a}};\n"
    "  assign unpacked_arr[0] = a;\n"
    "  assign y = lp_bus;\n"
    "  leaf u_l (.i(packed2d[1]), .o());\n"
    "endmodule\n";
}  // namespace

TEST(TracerCornerR6D, LocalparamAndMultidimWidths) {
  QTemporaryDir tmp;
  ASSERT_TRUE(r6st::writeFile(tmp.path(), "top.sv", kTop));
  const hv::HierarchyResult hr = r6st::extract(tmp.path(), "top");
  ASSERT_TRUE(hr.ok);
  const DesignGraph g = graphFromHierarchy(hr);
  const TraceResult lp = traceSignal(g, "lp_bus");
  EXPECT_TRUE(lp.ok);
  EXPECT_TRUE(lp.found);
  EXPECT_EQ(lp.netWidth, 8);
  const TraceResult ad = traceSignal(g, "addr");
  EXPECT_TRUE(ad.ok);
  EXPECT_EQ(ad.netWidth, 4);
  const TraceResult p2 = traceSignal(g, "packed2d");
  EXPECT_TRUE(p2.ok);
  EXPECT_TRUE(p2.found);
  EXPECT_EQ(p2.netWidth, 32);
  const TraceResult p2s = traceSignal(g, "packed2d[15:8]");
  EXPECT_TRUE(p2s.ok);
  EXPECT_EQ(p2s.width, 8);
  ASSERT_FALSE(p2s.loads.empty());
  EXPECT_EQ(p2s.loads.at(0).port, "i");
  EXPECT_EQ(p2s.loads.at(0).slice, "[15:8]");
  EXPECT_EQ(p2s.loads.at(0).width, 8);
  const TraceResult ua = traceSignal(g, "unpacked_arr");
  EXPECT_TRUE(ua.ok);
  EXPECT_TRUE(ua.found);
  EXPECT_EQ(ua.netWidth, 32);
}
