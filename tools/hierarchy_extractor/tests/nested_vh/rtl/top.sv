`include "top_defs.vh"
module top (
  input  logic [`TOP_WIDTH-1:0] d,
  input  logic                  clk,
  output logic [`TOP_WIDTH-1:0] q
);
  localparam int DEPTH = `TOP_DEPTH;
  sub u_sub (.clk(clk), .d(d[0]), .q(q[0]));
  assign q[`TOP_WIDTH-1:1] = '0;
endmodule
