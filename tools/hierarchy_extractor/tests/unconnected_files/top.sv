module top (
  input  logic clk,
  input  logic [3:0] d,
  output logic [3:0] q
);
  used_a u_a (.clk(clk), .d(d), .q(q));
endmodule
