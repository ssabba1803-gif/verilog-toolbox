module top (
  input  logic       clk,
  input  logic       rst_n,
  input  logic [3:0] req_in,
  output logic [3:0] irq_mon,
  output logic       busy_o
);
  logic [3:0] irq_pending;
  logic [3:0] dbg_cnt;
  logic [3:0] dbg_cnt_q;
  logic       busy_w;
  mid u_mid (.clk(clk), .rst_n(rst_n), .i_req(req_in), .o_irq(irq_pending),
             .o_busy(busy_w));
  dma u_dma (.clk(clk), .i_irq(irq_pending[0]), .i_dbg(dbg_cnt_q[3:2]),
             .o_err());
  assign dbg_cnt_q = dbg_cnt;
  assign irq_mon = irq_pending;
  assign busy_o = busy_w;
endmodule
