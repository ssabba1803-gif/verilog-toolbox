#include "DemoGraph.h"

namespace demo {

using sig::PortDir;

// 포트 연결 목록: irq_pending 예시 + rst_n + bus_err + dbg_cnt + spare_net.
void addDemoEndpoints(sig::DesignGraph& g) {
  g.endpoints = {
      demoEp("chip_top.u_apb_reg", "apb_reg_slave", "apb_reg_slave.v",
             118, "o_irq_vec", "[3:0]", PortDir::Output, "irq_pending"),
      demoEp("chip_top.u_intr_ctrl", "intr_ctrl", "intr_ctrl.v", 42,
             "i_src", "[3:0]", PortDir::Input, "irq_pending"),
      demoEp("chip_top.u_dma_ch0", "dma_ch", "dma_ch.v", 87,
             "i_err_flag", "[0]", PortDir::Input, "irq_pending"),
      demoEp("chip_top", "chip_top", "chip_top.v", 204, "o_irq_mon",
             "[3:0]", PortDir::Output, "irq_pending"),
      demoEp("chip_top", "chip_top", "chip_top.v", 12, "rst_n", "",
             PortDir::Input, "rst_n"),
      demoEp("chip_top.u_apb_reg", "apb_reg_slave", "apb_reg_slave.v", 22,
             "rst_n", "", PortDir::Input, "rst_n"),
      demoEp("chip_top.u_intr_ctrl", "intr_ctrl", "intr_ctrl.v", 15,
             "rst_n", "", PortDir::Input, "rst_n"),
      demoEp("chip_top.u_apb_reg", "apb_reg_slave", "apb_reg_slave.v",
             120, "bus_err_o", "", PortDir::Output, "bus_err"),
      demoEp("chip_top.u_intr_ctrl", "intr_ctrl", "intr_ctrl.v", 44,
             "bus_err_o", "", PortDir::Output, "bus_err"),
      demoEp("chip_top.u_dma_ch0", "dma_ch", "dma_ch.v", 90, "bus_err_i",
             "", PortDir::Input, "bus_err"),
      demoEp("chip_top", "chip_top", "chip_top.v", 268, "bus_err_pad", "",
             PortDir::Output, "bus_err"),
      demoEp("chip_top.u_intr_ctrl", "intr_ctrl", "intr_ctrl.v", 61,
             "dbg_cnt_o", "[7:0]", PortDir::Output, "dbg_cnt_q"),
      demoEp("chip_top.u_dma_ch0", "dma_ch", "dma_ch.v", 105, "dbg_cnt_i",
             "[7:0]", PortDir::Input, "dbg_cnt_q"),
      demoEp("chip_top.u_apb_reg", "apb_reg_slave", "apb_reg_slave.v",
             133, "dbg_hi_i", "[7:4]", PortDir::Input, "dbg_cnt_q"),
      demoEp("chip_top", "chip_top", "chip_top.v", 172, "dbg_cnt_pad",
             "[7:0]", PortDir::Output, "dbg_cnt_q"),
      demoEp("chip_top.u_apb_reg", "apb_reg_slave", "apb_reg_slave.v",
             141, "spare_i", "", PortDir::Input, "spare_net"),
  };
}

}  // namespace demo
