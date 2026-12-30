// Test fixture: non-ANSI ports + active-high reset (no video pairs)
module simple_comb (
  a,
  b,
  clk,
  rst,
  y,
  bus_o
);
  parameter BUS_W = 4;
  input a;
  input b;
  input clk;
  input rst;
  output y;
  output [BUS_W-1:0] bus_o;
  assign y = a & b;
endmodule
