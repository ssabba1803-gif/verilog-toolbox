`include "sub_defs.vh"
module sub (
  input  logic clk,
  input  logic d,
  output logic q
);
  localparam int STAGES = `SUB_PIPE_STAGES;
  deep u_deep (.clk(clk), .d(d), .q(q));
endmodule
