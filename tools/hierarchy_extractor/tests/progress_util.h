#pragma once
#include <QDir>
#include <QFile>
#include <QFileInfo>
#include <QString>
#include <cstdio>
#include <string>
#include <vector>
#include "api/HierarchyExtractor.h"

namespace pgutil {

inline void writeFile(const QString& path, const std::string& text) {
  QDir().mkpath(QFileInfo(path).absolutePath());
  QFile f(path);
  (void)f.open(QIODevice::WriteOnly);
  f.write(text.c_str(), static_cast<qint64>(text.size()));
}

// top + leaves개의 leaf 모듈(.sv 파일)을 만든 하나의 설계를 생성한다.
inline void makeDesign(const QString& dir, int leaves) {
  std::string top = "module top(input wire clk, input wire rst_n,\n"
                    "  input wire [15:0] din, output wire [15:0] dout);\n";
  for (int i = 0; i < leaves; ++i) {
    char name[32];
    snprintf(name, sizeof(name), "leaf_%03d", i);
    const std::string mod = std::string("module ") + name +
        "(input wire clk, input wire rst_n, input wire [15:0] d_in,\n"
        "  output wire [15:0] d_out);\n"
        "  wire [15:0] w_a;\n  reg [15:0] r_q;\n"
        "  assign w_a = d_in ^ r_q;\n"
        "  always @(posedge clk) r_q <= w_a;\n"
        "  assign d_out = r_q;\nendmodule\n";
    writeFile(dir + "/" + name + ".sv", mod);
    char lines[200];
    snprintf(lines, sizeof(lines),
             "  wire [15:0] n_%03d;\n"
             "  leaf_%03d u_leaf%03d(.clk(clk), .rst_n(rst_n), "
             ".d_in(din), .d_out(n_%03d));\n", i, i, i, i);
    top += lines;
  }
  top += "  assign dout = n_000;\nendmodule\n";
  writeFile(dir + "/top.sv", top);
}

struct Event {
  int stage = 0;
  std::string detail;
  int filesFound = 0;
  int moduleCount = 0;
  int instanceCount = 0;
  int signalCount = 0;
  double elapsedMs = 0.0;
};

inline hv::ExtractCallbacks recorder(std::vector<Event>& ev) {
  hv::ExtractCallbacks cb;
  cb.onProgress = [&ev](const hv::LoadProgress& p) {
    ev.push_back(Event{static_cast<int>(p.stage), p.detail, p.filesFound,
                       p.moduleCount, p.instanceCount, p.signalCount,
                       p.elapsedMs});
  };
  return cb;
}

inline bool hasDetail(const std::vector<Event>& ev, const std::string& part) {
  for (const Event& e : ev) {
    if (e.detail.find(part) != std::string::npos) { return true; }
  }
  return false;
}

}  // namespace pgutil
