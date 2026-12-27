module top (
  input  logic clk,
  input  logic d,
  output logic q
);
  dup_mod u_dup (.clk(clk), .d(d), .q(q));
endmodule
