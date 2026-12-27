module top (
  input  logic clk,
  input  logic d,
  output logic q
);
  good_a u_good (.clk(clk), .d(d), .q(q));
  broken_mod u_broken (.clk(clk), .d(d), .q());
endmodule
