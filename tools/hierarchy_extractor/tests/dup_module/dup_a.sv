module dup_mod (
  input  logic clk,
  input  logic d,
  output logic q
);
  leaf u_leaf_a (.clk(clk), .d(d), .q(q));
endmodule
