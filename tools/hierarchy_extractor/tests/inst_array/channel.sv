module channel (
  input  logic clk,
  input  logic d,
  output logic q
);
  sub u_sub (.clk(clk), .d(d), .q(q));
endmodule
