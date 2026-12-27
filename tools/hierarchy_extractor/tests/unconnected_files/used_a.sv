`include "used_defs.vh"
module used_a (
  input  logic clk,
  input  logic [`USED_WIDTH-1:0] d,
  output logic [`USED_WIDTH-1:0] q
);
  used_b u_b (.clk(clk), .d(d[0]), .q(q[0]));
  assign q[`USED_WIDTH-1:1] = '0;
endmodule
