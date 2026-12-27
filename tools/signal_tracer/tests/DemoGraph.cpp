#include "DemoGraph.h"

namespace demo {

using sig::NetAlias;
using sig::NetInfo;
using sig::PortDir;
using sig::PortEndpoint;

PortEndpoint demoEp(const char* inst, const char* mod, const char* file,
                    int line, const char* port, const char* slice,
                    PortDir dir, const char* net) {
  PortEndpoint e;
  e.instance = inst;
  e.module = mod;
  e.file = file;
  e.line = line;
  e.port = port;
  e.slice = slice;
  e.direction = dir;
  e.topNet = net;
  return e;
}

namespace {

NetInfo net(const char* name, int width, const char* kind, const char* file,
            int line) {
  NetInfo n;
  n.name = name;
  n.width = width;
  n.kind = kind;
  n.file = file;
  n.line = line;
  return n;
}

}  // namespace

// 신호 5종: 예시(irq), Top In(rst_n), 다중 구동(bus_err),
// assign 경유(dbg_cnt), Driver 없음(spare_net).
sig::DesignGraph buildDemoGraph() {
  using sig::DesignGraph;
  DesignGraph g;
  g.topName = "chip_top";
  g.instances = {
      {"chip_top", "chip_top", "chip_top.v", 1, true},
      {"chip_top.u_apb_reg", "apb_reg_slave", "apb_reg_slave.v", 118,
       false},
      {"chip_top.u_intr_ctrl", "intr_ctrl", "intr_ctrl.v", 42, false},
      {"chip_top.u_dma_ch0", "dma_ch", "dma_ch.v", 87, false},
  };
  g.nets = {
      net("irq_pending", 4, "wire", "chip_top.v", 180),
      net("rst_n", 1, "wire", "chip_top.v", 24),
      net("bus_err", 1, "wire", "chip_top.v", 260),
      net("dbg_cnt", 8, "wire", "chip_top.v", 140),
      net("dbg_cnt_q", 8, "wire", "chip_top.v", 150),
      net("spare_net", 1, "wire", "chip_top.v", 300),
  };
  g.aliases = {
      NetAlias{"dbg_cnt", "dbg_cnt_q", "assign", "chip_top.v", 150},
  };
  addDemoEndpoints(g);
  return g;
}

}  // namespace demo
