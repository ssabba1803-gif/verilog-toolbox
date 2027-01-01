#include <gtest/gtest.h>
#include <filesystem>
#include <regex>
#include <set>
#include <string>
#include "TestUtil.h"
#include "PptxUtil.h"
#include "DemoGraph.h"
#include "../core/tracer/SignalTracer.h"
#include "../core/exporter/SvgEmitter.h"

using namespace sig;

TEST(Svg, BasicStructureAndPalette) {
  DesignGraph g = demo::buildDemoGraph();
  TraceResult r = traceSignal(g, "irq_pending");
  std::string svg = emitSvg(testutil::specOf(r));
  EXPECT_EQ(svg.rfind("<?xml", 0), 0u);
  EXPECT_NE(svg.find("width=\"1280\""), std::string::npos);
  EXPECT_NE(svg.find("height=\"960\""), std::string::npos);
  EXPECT_NE(svg.find("viewBox=\"0 0 720 540\""), std::string::npos);
  const char* colors[] = {"#FFFFFF", "#8B5CF6", "#F5F3FF",
                          "#5B21B6", "#1F7A4C", "#B45309"};
  for (const char* c : colors) {
    EXPECT_NE(svg.find(c), std::string::npos) << c;
  }
  EXPECT_NE(svg.find("Top Hierarchy View"), std::string::npos);
  EXPECT_NE(svg.find("DRIVER"), std::string::npos);
  EXPECT_NE(svg.find("LOAD 1"), std::string::npos);
  EXPECT_NE(svg.find("TOP OUT"), std::string::npos);
  EXPECT_NE(svg.find("연결 상세 요약"), std::string::npos);
}

TEST(Svg, OnlyBasicElements) {
  DesignGraph g = demo::buildDemoGraph();
  const char* sigs[] = {"irq_pending", "rst_n", "bus_err", "dbg_cnt",
                        "spare_net", "missing"};
  std::regex tagRe("<([A-Za-z][A-Za-z0-9:]*)");
  for (const char* s : sigs) {
    std::string svg = emitSvg(testutil::specOf(traceSignal(g, s)));
    std::set<std::string> tags;
    auto it = std::sregex_iterator(svg.begin(), svg.end(), tagRe);
    for (; it != std::sregex_iterator(); ++it) {
      tags.insert((*it)[1].str());
    }
    std::set<std::string> allowed = {"svg", "rect", "line", "path",
                                     "text"};
    for (const std::string& t : tags) {
      EXPECT_EQ(allowed.count(t), 1u) << s << " tag=" << t;
    }
  }
}

TEST(Svg, HeaderFooterClutterRemoved) {
  DesignGraph g = demo::buildDemoGraph();
  SlideSpec spec = testutil::specOf(traceSignal(g, "irq_pending"), 2, 5);
  spec.caption = "SIGNAL TRACE | test caption (4:3 PPT)";
  std::string svg = emitSvg(spec);
  EXPECT_EQ(svg.find("SIGNAL TRACE"), std::string::npos);
  EXPECT_EQ(svg.find("신호 연결도"), std::string::npos);
  EXPECT_EQ(svg.find("슬라이스 · 계층 자동 추적"), std::string::npos);
  EXPECT_EQ(svg.find("verilog-toolbox · Signal Tracer"),
            std::string::npos);
  EXPECT_EQ(svg.find("2 / 5"), std::string::npos);
  EXPECT_NE(svg.find("Top Hierarchy View"), std::string::npos);
  EXPECT_NE(svg.find("연결 상세 요약"), std::string::npos);
}

TEST(Svg, WritesToNonAsciiUtf8Path) {
  DesignGraph g = demo::buildDemoGraph();
  SlideSpec spec = testutil::specOf(traceSignal(g, "irq_pending"));
  const std::string dir = std::string(ST_OUT_DIR) + "/svg_한글_경로";
  std::filesystem::create_directories(pptxutil::utf8Path(dir));
  const std::string path = dir + "/연결도.svg";
  std::string err;
  ASSERT_TRUE(writeSvgFile(path, spec, &err)) << err;
  EXPECT_EQ(pptxutil::readAll(path).rfind("<?xml", 0), 0u);
  std::error_code ec;
  std::filesystem::remove_all(pptxutil::utf8Path(dir), ec);
}
