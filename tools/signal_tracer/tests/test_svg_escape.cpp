#include <gtest/gtest.h>
#include <string>
#include "TestUtil.h"
#include "TestGraphs.h"
#include "TestFan.h"
#include "../core/tracer/SignalTracer.h"
#include "../core/exporter/SvgEmitter.h"
#include "../core/exporter/TextMetrics.h"

using namespace sig;

TEST(Svg, EscapesAndStripsControlChars) {
  DesignGraph g = testutil::escapeGraph();
  TraceResult r = traceSignal(g, "sig<&>\"'");
  std::string svg = emitSvg(testutil::specOf(r));
  EXPECT_NE(svg.find("&lt;"), std::string::npos);
  EXPECT_NE(svg.find("&gt;"), std::string::npos);
  EXPECT_NE(svg.find("&amp;"), std::string::npos);
  EXPECT_NE(svg.find("&quot;"), std::string::npos);
  EXPECT_NE(svg.find("&#39;"), std::string::npos);
  EXPECT_EQ(svg.find("<&>"), std::string::npos);
  EXPECT_EQ(svg.find('\x01'), std::string::npos);
  EXPECT_EQ(svg.find("u_drv&\"1"), std::string::npos);
}

TEST(Svg, LongNamesAreTruncated) {
  DesignGraph g = testutil::manyLoadsGraph(3);
  g.endpoints[1].instance =
      "chip_top.u_very_long_memory_controller_subblock_"
      "with_an_extremely_long_instance_name_1234567890";
  TraceResult r = traceSignal(g, "fan_sig");
  std::string svg = emitSvg(testutil::specOf(r));
  EXPECT_NE(svg.find("…"), std::string::npos);
  EXPECT_EQ(svg.find("extremely_long_instance_name_1234567890"),
            std::string::npos);
}

TEST(TextMetrics, FitAndWidth) {
  EXPECT_NEAR(textWidth("가나다", 10, false), 30.0, 0.01);
  EXPECT_NEAR(textWidth("abc", 10, false), 16.2, 0.01);
  std::string longText(200, 'x');
  std::string fit = fitText(longText, 80, 9, false);
  EXPECT_NE(fit.find("…"), std::string::npos);
  EXPECT_LE(textWidth(fit, 9, false), 80.0);
  EXPECT_EQ(fitText("short", 80, 9, false), "short");
}
