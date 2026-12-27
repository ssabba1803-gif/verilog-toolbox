module mid_a (
  input  logic clk,
  input  logic d,
  input  logic en,
  output logic q
);
  logic q0, q1;
  leaf u_leaf0 (.clk(clk), .d(d), .q(q0));
  leaf u_leaf1 (.clk(clk), .d(d & en), .q(q1));
  assign q = q0 | q1;
endmodule
