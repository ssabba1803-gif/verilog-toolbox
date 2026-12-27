#include "TestHarness.h"

namespace {

const hv::ConnPort* findPort(const hv::ConnectGraph& g, const std::string& inst,
                             const std::string& port) {
  for (const auto& p : g.ports) {
    if (p.instance == inst && p.port == port) { return &p; }
  }
  return nullptr;
}

const hv::ConnNet* findNet(const hv::ConnectGraph& g, const std::string& name) {
  for (const auto& n : g.nets) {
    if (n.name == name) { return &n; }
  }
  return nullptr;
}

bool hasAlias(const hv::ConnectGraph& g, const std::string& a,
              const std::string& b) {
  for (const auto& al : g.aliases) {
    if (al.fromNet == a && al.toNet == b) { return true; }
    if (al.fromNet == b && al.toNet == a) { return true; }
  }
  return false;
}

int countPort(const hv::ConnectGraph& g, const std::string& port) {
  int n = 0;
  for (const auto& p : g.ports) {
    if (p.port == port) { n++; }
  }
  return n;
}

}  // namespace

HV_TEST(ConnectGraph) {
  const hv::HierarchyResult r =
      hv::extractHierarchy(hvtest::folderConfig("connect_case"));
  ctx.check(r.ok && r.selectedTop == "top", "ok auto top");
  const hv::ConnectGraph& g = r.connect;
  ctx.check(g.topName == "top", "top name");
  const auto* irq = findNet(g, "irq_pending");
  ctx.check(irq != nullptr && irq->width == 4, "irq_pending net 4-bit");
  const auto* req = findNet(g, "req_in");
  ctx.check(req != nullptr && req->width == 4, "req_in net 4-bit");
  const auto* drv = findPort(g, "top.u_mid.u_leaf", "o_y");
  ctx.check(drv != nullptr && drv->direction == "Output" &&
                drv->net == "irq_pending" && drv->slice.empty(),
            "leaf o_y drives irq_pending");
  ctx.check(findPort(g, "top.u_mid", "o_irq") == nullptr,
            "pass-through output port removed");
  ctx.check(findPort(g, "top.u_mid", "i_req") == nullptr,
            "pass-through input port removed");
  const auto* ld0 = findPort(g, "top.u_dma", "i_irq");
  ctx.check(ld0 != nullptr && ld0->direction == "Input" &&
                ld0->net == "irq_pending" && ld0->slice == "[0]",
            "dma i_irq load bit slice [0]");
  const auto* ld1 = findPort(g, "top.u_dma", "i_dbg");
  ctx.check(ld1 != nullptr && ld1->net == "dbg_cnt_q" &&
                ld1->slice == "[3:2]",
            "dma i_dbg load slice [3:2]");
  const auto* leafIn = findPort(g, "top.u_mid.u_leaf", "i_x");
  ctx.check(leafIn != nullptr && leafIn->direction == "Input" &&
                leafIn->net == "req_in",
            "leaf i_x load on req_in");
  const auto* topIn = findPort(g, "top", "req_in");
  ctx.check(topIn != nullptr && topIn->direction == "Input" &&
                topIn->net == "req_in",
            "top input port endpoint");
  const auto* topOut = findPort(g, "top", "irq_mon");
  ctx.check(topOut != nullptr && topOut->direction == "Output" &&
                topOut->net == "irq_mon",
            "top output port endpoint");
  ctx.check(countPort(g, "o_err") == 0, "unconnected o_err skipped");
  ctx.check(hasAlias(g, "irq_mon", "irq_pending"), "assign irq_mon alias");
  ctx.check(hasAlias(g, "dbg_cnt_q", "dbg_cnt"), "assign dbg_cnt_q alias");
  ctx.check(hasAlias(g, "busy_o", "busy_w"), "assign busy_o alias");
  ctx.check(hasAlias(g, "irq_pending", "req_in"), "leaf assign alias");
  ctx.check(hasAlias(g, "dbg_cnt_q", "u_dma.seen"), "dma seen alias");
}
