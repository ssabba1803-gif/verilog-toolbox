#include <gtest/gtest.h>
#include <chrono>
#include <string>
#include <vector>
#include "../core/tracer/CodeSignalIndex.h"

using namespace sig;

namespace {
std::string lineText(const CodeLine& line) {
  std::string out;
  for (const CodeSeg& s : line.segs) { out += s.text; }
  return out;
}
size_t markedCount(const CodeView& v) {
  size_t n = 0;
  for (const CodeLine& l : v.lines) {
    for (const CodeSeg& s : l.segs) {
      if (!s.signal.empty()) { ++n; }
    }
  }
  return n;
}
}  // namespace

TEST(CodeSignalIndex, CapsLargeFilesAndHandlesCrlf) {
  std::string text;
  for (int i = 0; i < 10; ++i) { text += "line data_in\r\n"; }
  const CodeView capped = buildCodeView(text, {"data_in"}, 4, 400);
  EXPECT_EQ(capped.lines.size(), 4u);
  EXPECT_EQ(capped.totalLines, 10);
  EXPECT_TRUE(capped.truncated);
  EXPECT_EQ(lineText(capped.lines[0]), "line data_in");
  const std::string longLine(120, 'a');
  const CodeView cut = buildCodeView(longLine + "\n", {"data_in"}, 100, 20);
  ASSERT_EQ(cut.lines.size(), 1u);
  EXPECT_TRUE(cut.lines[0].truncated);
  EXPECT_LE(lineText(cut.lines[0]).size(), 24u);
  EXPECT_EQ(lineText(cut.lines[0]).find("\xE2\x80\xA6"), 20u);
  const CodeView empty = buildCodeView("", {"data_in"}, 100, 100);
  EXPECT_EQ(empty.lines.size(), 0u);
  EXPECT_EQ(empty.totalLines, 0);
}

TEST(CodeSignalIndex, TwoThousandLinesFast) {
  std::vector<std::string> idx;
  for (int i = 0; i < 200; ++i) { idx.push_back("sig_" + std::to_string(i)); }
  std::string text;
  for (int i = 0; i < 3000; ++i) {
    text += "  assign sig_" + std::to_string(i % 250) + " = sig_" +
            std::to_string((i + 3) % 200) + " & sig_7; // signal\n";
  }
  const auto t0 = std::chrono::steady_clock::now();
  const CodeView v = buildCodeView(text, idx, 4000, 400);
  const double ms = std::chrono::duration<double, std::milli>(
      std::chrono::steady_clock::now() - t0).count();
  EXPECT_EQ(v.lines.size(), 3000u);
  EXPECT_LT(ms, 60.0);
  EXPECT_GT(markedCount(v), 8000u);
}
