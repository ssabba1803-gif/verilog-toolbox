#include <gtest/gtest.h>
#include <map>
#include <string>
#include "realworld_util.h"
#include "parser/ExpressionEval.h"
#include "parser/WidthCalculator.h"

using namespace vpe;

namespace {
const char* kParenSrc =
    "module paren #(\n"
    "  parameter int AW = 4,\n"
    "  parameter int DEPTH = 16\n"
    ") (\n"
    "  input  wire [(1<<AW)-1:0] x [0:3],\n"
    "  input  wire [AW-1:0] y [0:(1<<2)-1],\n"
    "  input  logic [$clog2(DEPTH)-1:0] z,\n"
    "  output wire [7:0] plain\n"
    ");\n"
    "endmodule\n";

const PortInfo* portOf(const ExtractResult& r, const std::string& name) {
  for (const ModuleInfo& m : r.modules) {
    for (const PortInfo& p : m.ports) {
      if (p.name == name) { return &p; }
    }
  }
  return nullptr;
}

RawPort rawPort(const std::string& range, const std::string& array,
                const std::string& type, int slangWidth = -1) {
  RawPort p;
  p.direction = "input";
  p.rangeText = range;
  p.arrayText = array;
  p.dataType = type;
  p.slangWidth = slangWidth;
  return p;
}
}  // namespace

TEST(ParenRange, ShiftAndClog2ExpressionsEvaluate) {
  EXPECT_EQ(evalExpr("1<<4", {}).value(), 16);
  EXPECT_EQ(evalExpr("(1<<AW)-1", {{"AW", 4}}).value(), 15);
  EXPECT_EQ(evalExpr("$clog2(1<<4)", {}).value(), 4);
  EXPECT_EQ(evalExpr("32>>2", {}).value(), 8);
  EXPECT_EQ(evalExpr("-8>>>1", {}).value(), -4);
  EXPECT_FALSE(evalExpr("16<<-1", {}).has_value());
  EXPECT_FALSE(evalExpr("1<<63", {}).has_value());
  EXPECT_FALSE(evalExpr("1<2", {}).has_value());
}

TEST(ParenRange, WidthCombinesRangeAndArrayWithParens) {
  const std::map<std::string, long long> vars = {{"AW", 4},
                                                 {"DEPTH", 16}};
  WidthResult x = computeWidth(
      rawPort("[(1<<AW)-1:0]", "[0:3]", "wire"), vars, {});
  EXPECT_EQ(x.state, WidthState::Resolved);
  EXPECT_EQ(x.value, 64);
  WidthResult y = computeWidth(
      rawPort("[AW-1:0]", "[0:(1<<2)-1]", "wire"), vars, {});
  EXPECT_EQ(y.state, WidthState::Resolved);
  EXPECT_EQ(y.value, 16);
  WidthResult z = computeWidth(
      rawPort("[$clog2(DEPTH)-1:0]", "", "logic"), vars, {});
  EXPECT_EQ(z.state, WidthState::Resolved);
  EXPECT_EQ(z.value, 4);
}

TEST(ParenRange, EmptyScrapeKeepsSlangWidthFallback) {
  WidthResult custom = computeWidth(rawPort("", "", "my_bus_t", 8), {}, {});
  EXPECT_EQ(custom.state, WidthState::Resolved);
  EXPECT_EQ(custom.value, 8);
  WidthResult wire = computeWidth(rawPort("", "", "wire", 8), {}, {});
  EXPECT_EQ(wire.state, WidthState::Resolved);
  EXPECT_EQ(wire.value, 8);
  WidthResult unknown = computeWidth(rawPort("", "", "logic", -1), {}, {});
  EXPECT_EQ(unknown.state, WidthState::Unresolved);
}

TEST(ParenRange, PipelineKeepsRangeArrayAndBitDepth) {
  if (SlangFrontend().run(FrontendOptions()).parserVersion.find("미연결") !=
      std::string::npos) {
    GTEST_SKIP() << "slang 미연결 빌드";
  }
  const rw::fs::path dir = rw::freshDir("vpe_paren_range");
  const std::string path = rw::writeFile(dir / "paren.v", kParenSrc);
  ExtractConfig cfg;
  cfg.inputFiles = {path};
  cfg.allowSvExtension = true;
  SlangFrontend fe;
  ExtractResult r = analyzeInputs(cfg, fe, (dir / "tmp").string());
  EXPECT_NE(r.status, "error");
  ASSERT_EQ(r.modules.size(), 1u);
  const PortInfo* x = portOf(r, "x");
  const PortInfo* y = portOf(r, "y");
  const PortInfo* z = portOf(r, "z");
  const PortInfo* plain = portOf(r, "plain");
  ASSERT_NE(x, nullptr);
  ASSERT_NE(y, nullptr);
  ASSERT_NE(z, nullptr);
  ASSERT_NE(plain, nullptr);
  EXPECT_EQ(x->range, "[(1<<AW)-1:0]");
  EXPECT_EQ(x->array, "[0:3]");
  EXPECT_TRUE(x->widthKnown);
  EXPECT_EQ(x->bitDepth, 64);
  EXPECT_EQ(x->parseStatus, "ok");
  EXPECT_EQ(y->range, "[AW-1:0]");
  EXPECT_EQ(y->array, "[0:(1<<2)-1]");
  EXPECT_TRUE(y->widthKnown);
  EXPECT_EQ(y->bitDepth, 16);
  EXPECT_EQ(z->range, "[$clog2(DEPTH)-1:0]");
  EXPECT_EQ(z->array, "");
  EXPECT_TRUE(z->widthKnown);
  EXPECT_EQ(z->bitDepth, 4);
  EXPECT_EQ(plain->range, "[7:0]");
  EXPECT_EQ(plain->bitDepth, 8);
  rw::fs::remove_all(dir);
}
