#pragma once
#include <string>
#include "../core/tracer/SignalTypes.h"

namespace testutil {

// 특수문자·제어문자·긴 이름이 섞인 작은 그래프 (이스케이프 검증용).
inline sig::DesignGraph escapeGraph() {
  using namespace sig;
  DesignGraph g;
  g.topName = "top<&>";
  g.nets = {{"sig<&>\"'", 2, "wire", "a<b>.v", 3}};
  PortEndpoint d;
  d.instance = "top<&>.u_drv&\"1";
  d.module = "m<od>";
  d.file = "drv<&>.v";
  d.line = 7;
  d.port = "o_<x>&\"";
  d.slice = "[1:0]";
  d.direction = PortDir::Output;
  d.topNet = "sig<&>\"'";
  PortEndpoint l = d;
  l.instance = "top<&>.u_load\x01" "name";
  l.file = "load\"&'.v";
  l.port = "i_<y>";
  l.direction = PortDir::Input;
  l.slice = "[0]";
  g.endpoints = {d, l};
  return g;
}

// 대형 그래프: nets개 넷 × loadsPerNet개 Load + Driver 1개씩.
inline sig::DesignGraph largeGraph(int nets, int loadsPerNet) {
  using namespace sig;
  DesignGraph g;
  g.topName = "soc_top";
  for (int i = 0; i < nets; ++i) {
    std::string net = "bus_" + std::to_string(i);
    g.nets.push_back({net, 4, "wire", "soc_top.v", 10 + i});
    PortEndpoint d;
    d.instance = "soc_top.u_drv_" + std::to_string(i % 20);
    d.module = "drv";
    d.file = "drv.v";
    d.line = 100 + i;
    d.port = "o_bus";
    d.slice = "[3:0]";
    d.direction = PortDir::Output;
    d.topNet = net;
    g.endpoints.push_back(d);
    for (int k = 0; k < loadsPerNet; ++k) {
      PortEndpoint l = d;
      l.instance = "soc_top.u_load_" + std::to_string(k);
      l.port = "i_bus";
      l.direction = PortDir::Input;
      l.slice = k % 2 == 0 ? "[3:0]" : "[0]";
      g.endpoints.push_back(l);
    }
  }
  return g;
}

}  // namespace testutil
