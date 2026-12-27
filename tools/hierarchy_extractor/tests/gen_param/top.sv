module top (
  input  logic        clk,
  input  logic [15:0] d,
  output logic [15:0] q
);
  mid #(.N(2)) u_mid_n2 (.clk(clk), .d(d[7:0]), .q());
  mid #(.N(3)) u_mid_n3 (.clk(clk), .d(d[7:0]), .q());
  leaf #(.W(16)) u_leaf16 (.clk(clk), .d(d), .q(q));
endmodule
