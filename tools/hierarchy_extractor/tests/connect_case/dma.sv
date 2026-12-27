module dma (
  input  logic       clk,
  input  logic       i_irq,
  input  logic [1:0] i_dbg,
  output logic       o_err
);
  logic [1:0] seen;
  assign seen = i_dbg;
  assign o_err = i_irq & (|seen);
endmodule
