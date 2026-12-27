#pragma once
#include <string>
#include "../core/tracer/SignalTypes.h"

namespace testutil {

// 한 넷에 Load가 many개 매달린 그래프 (다수 Load 표/블록도 검증).
inline sig::DesignGraph manyLoadsGraph(int many) {
  using namespace sig;
  DesignGraph g;
  g.topName = "chip_top";
  g.nets = {{"fan_sig", 4, "wire", "chip_top.v", 50}};
  PortEndpoint d;
  d.instance = "chip_top.u_drv";
  d.module = "drv";
  d.file = "drv.v";
  d.line = 10;
  d.port = "o_fan";
  d.slice = "[3:0]";
  d.direction = PortDir::Output;
  d.topNet = "fan_sig";
  g.endpoints.push_back(d);
  for (int k = 0; k < many; ++k) {
    PortEndpoint l = d;
    l.instance = "chip_top.u_sink_" + std::to_string(k + 1);
    l.port = "i_fan";
    l.direction = PortDir::Input;
    l.slice = k % 3 == 0 ? "[0]" : "[3:0]";
    g.endpoints.push_back(l);
  }
  return g;
}

}  // namespace testutil
