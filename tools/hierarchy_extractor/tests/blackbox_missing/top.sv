module top (
  input  logic clk,
  input  logic d,
  output logic q
);
  known_a u_known (.clk(clk), .d(d), .q(q));
  missing_sub #(.W(4)) u_missing (.clk(clk), .d(d), .q());
endmodule
