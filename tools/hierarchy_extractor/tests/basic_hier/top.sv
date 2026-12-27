module top (
  input  logic clk,
  input  logic d,
  input  logic en,
  output logic q
);
  logic qa0, qa1, qb0;
  mid_a u_a0 (.clk(clk), .d(d), .en(en), .q(qa0));
  mid_a u_a1 (.clk(clk), .d(~d), .en(en), .q(qa1));
  mid_b u_b0 (.clk(clk), .d(d), .q(qb0));
  assign q = qa0 ^ qa1 ^ qb0;
endmodule
