#include <gtest/gtest.h>
#include <string>
#include "parser/SlangPortSourceInternal.h"
#include "parser/SourceSnapshot.h"

using namespace vpe;
using namespace vpe::slangdetail::srcscan;

TEST(SourceScan, DeclKeywordStopsAtStatementBoundary) {
  const std::string src =
      "module a (input [3:0] x); endmodule\n"
      "module b (y);\n"
      "  output [7:0] y;\n"
      "endmodule\n";
  const SourceSnapshot snap = makeSourceSnapshot(src);
  const std::string& clean = snap.clean;
  const size_t yPos = src.find("y);\n  output");
  EXPECT_EQ(lastDeclKeyword(snap, yPos), std::string::npos);
  const size_t yDecl = src.rfind("y;");
  EXPECT_EQ(lastDeclKeyword(snap, yDecl), src.find("output"));
  const size_t xName = src.find("x)");
  const size_t inPos = src.find("input");
  EXPECT_EQ(lastDeclKeyword(snap, xName), inPos);
  EXPECT_EQ(bracketsBetween(clean, inPos, xName), "[3:0]");
}

TEST(SourceScan, CommentBracketsAreNotRanges) {
  const std::string src =
      "module top (input a, // output [7:0] note,\n"
      "  b);\n";
  const SourceSnapshot snap = makeSourceSnapshot(src);
  const std::string& clean = snap.clean;
  const size_t bPos = src.rfind("b);");
  const size_t inPos = src.find("input");
  EXPECT_EQ(lastDeclKeyword(snap, bPos), inPos);
  EXPECT_EQ(bracketsBetween(clean, inPos, bPos), "");
  EXPECT_EQ(clean.find_first_of(",;)", src.find("a,") + 1),
            src.find("a,") + 1);
}

TEST(SourceScan, ExactNamePrefersGivenColumn) {
  EXPECT_EQ(exactName("  input a, b;", "b", 12u), 11u);
  EXPECT_EQ(exactName("  input ab;", "b", 0u), std::string::npos);
  EXPECT_EQ(exactName("  x = aa;", "b", 0u), std::string::npos);
  EXPECT_EQ(exactName("  data,", "data", 3u), 2u);
  EXPECT_EQ(exactName("  data,", "data", 1u), 2u);
}

TEST(SourceScan, PortNamedRefOrModuleBusKeepsRange) {
  const std::string src =
      "module top (\n"
      "  input [7:0] module_bus,\n"
      "  output [3:0] ref\n"
      ");\n"
      "endmodule\n";
  const SourceSnapshot snap = makeSourceSnapshot(src);
  const std::string& clean = snap.clean;
  const size_t bus = src.find("module_bus");
  const size_t inPos = src.find("input");
  EXPECT_EQ(lastDeclKeyword(snap, bus), inPos);
  EXPECT_EQ(bracketsBetween(clean, inPos, bus), "[7:0]");
  const size_t refPos = src.find("ref");
  const size_t outPos = src.find("output");
  EXPECT_EQ(lastDeclKeyword(snap, refPos), outPos);
  EXPECT_EQ(bracketsBetween(clean, outPos, refPos), "[3:0]");
  // 문장 경계 검색도 이름 안의 'module'을 키워드로 보지 않는다.
  EXPECT_EQ(lastDeclKeyword(snap, bus), inPos);
}

TEST(SourceScan, ParenInsideRangeKeepsDeclarationAndArray) {
  const std::string src =
      "module top #(parameter int AW = 4) (\n"
      "  input  wire [(1<<AW)-1:0] x [0:3],\n"
      "  input  wire [AW-1:0] y [0:(1<<2)-1],\n"
      "  input  logic [$clog2(DEPTH)-1:0] z\n"
      ");\nendmodule\n";
  const SourceSnapshot snap = makeSourceSnapshot(src);
  const std::string& clean = snap.clean;
  const size_t xPos = src.find("] x") + 2;
  const size_t inX = src.find("input");
  EXPECT_EQ(lastDeclKeyword(snap, xPos), inX);
  EXPECT_EQ(bracketsBetween(clean, inX, xPos), "[(1<<AW)-1:0]");
  const size_t stopX = declStop(clean, xPos + 1);
  EXPECT_EQ(clean.substr(xPos, stopX - xPos), "x [0:3]");
  const size_t yPos = src.find("] y") + 2;
  const size_t inY = src.find("input", xPos);
  EXPECT_EQ(lastDeclKeyword(snap, yPos), inY);
  EXPECT_EQ(bracketsBetween(clean, inY, yPos), "[AW-1:0]");
  const size_t stopY = declStop(clean, yPos + 1);
  EXPECT_EQ(bracketsBetween(clean, yPos + 1, stopY), "[0:(1<<2)-1]");
  const size_t zPos = src.find("] z") + 2;
  const size_t inZ = src.find("input", yPos);
  EXPECT_EQ(lastDeclKeyword(snap, zPos), inZ);
  EXPECT_EQ(bracketsBetween(clean, inZ, zPos), "[$clog2(DEPTH)-1:0]");
  const size_t stopZ = declStop(clean, zPos + 1);
  EXPECT_EQ(bracketsBetween(clean, zPos + 1, stopZ), "");
}

TEST(SourceScan, ManyAnsiPortsUseNearestDeclaration) {
  std::string src = "module top (\n";
  for (int i = 0; i < 300; ++i) {
    src += "  input [7:0] in_" + std::to_string(i) + ",\n";
    src += "  output [3:0] out_" + std::to_string(i) + ",\n";
  }
  src += "  input last_in\n);\nendmodule\n";
  const SourceSnapshot snap = makeSourceSnapshot(src);
  const size_t lastPos = src.rfind("last_in");
  EXPECT_EQ(lastDeclKeyword(snap, lastPos), src.rfind("input", lastPos));
  const size_t outPos = src.rfind("out_299");
  EXPECT_EQ(lastDeclKeyword(snap, outPos), src.rfind("output", outPos));
}
