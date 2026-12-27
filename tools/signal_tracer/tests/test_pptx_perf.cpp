#include <gtest/gtest.h>
#include <chrono>
#include <cstdio>
#include <string>
#include <vector>
#include "TestUtil.h"
#include "TestGraphs.h"
#include "PptxUtil.h"
#include "../core/tracer/SignalTracer.h"
#include "../core/exporter/PptxEmitter.h"
#include "../core/exporter/SvgEmitter.h"

using namespace sig;

TEST(Pptx, FiftySlidesPerformance) {
  DesignGraph g = testutil::largeGraph(50, 4);
  std::vector<SlideSpec> slides;
  auto t0 = std::chrono::steady_clock::now();
  for (int i = 0; i < 50; ++i) {
    std::string s = "bus_" + std::to_string(i);
    slides.push_back(testutil::specOf(traceSignals(g, {s}).results[0]));
  }
  auto tTrace = std::chrono::steady_clock::now();
  std::vector<LayoutPlan> plans;
  for (int i = 0; i < 50; ++i) {
    plans.push_back(buildLayout(slides[i]));
  }
  auto tLayout = std::chrono::steady_clock::now();
  size_t svgBytes = 0;
  for (int i = 0; i < 50; ++i) {
    svgBytes += emitSvgPlan(plans[i]).size();
  }
  auto tSvg = std::chrono::steady_clock::now();
  PptxOptions opt;
  opt.title = "Perf 50 slides";
  std::string err;
  std::string path = pptxutil::outPath("perf_50_slides.pptx");
  ASSERT_TRUE(writePptx(path, slides, opt, &err)) << err;
  auto tPptx = std::chrono::steady_clock::now();
  using std::chrono::duration;
  using std::chrono::steady_clock;
  double traceMs = duration<double, std::milli>(tTrace - t0).count();
  double layoutMs = duration<double, std::milli>(tLayout - tTrace).count();
  double svgMs = duration<double, std::milli>(tSvg - tLayout).count();
  double pptxMs = duration<double, std::milli>(tPptx - tSvg).count();
  EXPECT_GT(svgBytes, 50000u);
  EXPECT_LT(pptxMs, 3000.0);
  std::printf("[PERF] 50 slides: trace=%.3f ms, layout=%.3f ms "
              "(%.3f/slide), svg=%.3f ms, pptx=%.3f ms (%.3f/slide)\n",
              traceMs, layoutMs, layoutMs / 50.0, svgMs, pptxMs,
              pptxMs / 50.0);
}

TEST(Pptx, WriteFailureReportsError) {
  std::vector<SlideSpec> slides = pptxutil::demoSlides();
  PptxOptions opt;
  std::string err;
  bool ok =
      writePptx("/nonexistent_dir_st/no/such/x.pptx", slides, opt, &err);
  EXPECT_FALSE(ok);
  EXPECT_FALSE(err.empty());
}
