module top (
  input  logic       clk,
  input  logic [3:0] d,
  output logic [3:0] q
);
  channel u_ch [3:0] (.clk(clk), .d(d), .q(q));
  channel u_single (.clk(clk), .d(d[0]), .q());
endmodule
