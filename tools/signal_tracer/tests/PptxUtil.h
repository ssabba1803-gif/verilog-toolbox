#pragma once
#include <filesystem>
#include <fstream>
#include <iterator>
#include <string>
#include <vector>
#include "TestUtil.h"
#include "DemoGraph.h"
#include "../core/tracer/SignalTracer.h"

namespace pptxutil {

inline std::string outPath(const std::string& name) {
  return std::string(ST_OUT_DIR) + "/" + name;
}

inline std::filesystem::path utf8Path(const std::string& path) {
  return std::filesystem::path(std::u8string(path.begin(), path.end()));
}

inline std::string readAll(const std::string& path) {
  std::ifstream f(utf8Path(path), std::ios::binary);
  return std::string(std::istreambuf_iterator<char>(f),
                     std::istreambuf_iterator<char>());
}

inline size_t countOf(const std::string& hay, const std::string& needle) {
  size_t n = 0;
  size_t pos = 0;
  while ((pos = hay.find(needle, pos)) != std::string::npos) {
    ++n;
    pos += needle.size();
  }
  return n;
}

inline std::vector<sig::SlideSpec> demoSlides() {
  sig::DesignGraph g = demo::buildDemoGraph();
  const char* sigs[] = {"irq_pending", "rst_n", "bus_err", "dbg_cnt",
                        "spare_net", "missing"};
  std::vector<sig::SlideSpec> slides;
  for (const char* s : sigs) {
    slides.push_back(testutil::specOf(sig::traceSignal(g, s)));
  }
  return slides;
}

}  // namespace pptxutil
