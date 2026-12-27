module mid_b (
  input  logic clk,
  input  logic d,
  output logic q
);
  leaf u_leaf2 (.clk(clk), .d(d), .q(q));
endmodule
