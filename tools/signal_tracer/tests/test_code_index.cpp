#include <gtest/gtest.h>
#include <string>
#include <vector>
#include "DemoGraph.h"
#include "../core/tracer/CodeSignalIndex.h"
#include "../core/tracer/SignalTracer.h"
#include "../core/adapter/GraphFromHierarchy.h"

using namespace sig;

namespace {
std::string lineText(const CodeLine& line) {
  std::string out;
  for (const CodeSeg& s : line.segs) { out += s.text; }
  return out;
}
std::vector<std::string> marked(const CodeView& v) {
  std::vector<std::string> out;
  for (const CodeLine& l : v.lines) {
    for (const CodeSeg& s : l.segs) {
      if (!s.signal.empty()) { out.push_back(s.signal); }
    }
  }
  return out;
}
}  // namespace

TEST(CodeSignalIndex, MarksOnlyExactIndexedIdentifiers) {
  const std::vector<std::string> idx = {"data_in", "irq_pending", "clk"};
  const std::string text =
      "assign data_in_x = data_in[3:0] & clk;\n"
      "  // irq_pending comment\n"
      "wire clk2; assign y = data_in[7];\n";
  const CodeView v = buildCodeView(text, idx, 4000, 400);
  ASSERT_EQ(v.lines.size(), 3u);
  EXPECT_EQ(v.totalLines, 3);
  EXPECT_FALSE(v.truncated);
  EXPECT_EQ(lineText(v.lines[0]), "assign data_in_x = data_in[3:0] & clk;");
  EXPECT_EQ(lineText(v.lines[1]), "  // irq_pending comment");
  const std::vector<std::string> m = marked(v);
  EXPECT_EQ(m, (std::vector<std::string>{"data_in", "clk",
                                         "irq_pending", "data_in"}));
  EXPECT_TRUE(isSignalName("data_in", idx));
  EXPECT_FALSE(isSignalName("data_in_x", idx));
  EXPECT_FALSE(isSignalName("clk2", idx));
}

TEST(CodeSignalIndex, ClickedTokenTracesInGraph) {
  DesignGraph g = demo::buildDemoGraph();
  const std::vector<std::string> idx = listSignalNames(g);
  const std::string src = "always @(posedge clk) irq_pending <= bus_err;\n";
  const CodeView v = buildCodeView(src, idx, 100, 200);
  const std::vector<std::string> hits = marked(v);
  ASSERT_FALSE(hits.empty());
  bool traced = false;
  for (const std::string& name : hits) {
    const TraceResult r = traceSignal(g, name);
    if (r.found && name == "irq_pending") {
      traced = r.drivers.size() == 1 && r.loads.size() == 2;
    }
  }
  EXPECT_TRUE(traced);
}
