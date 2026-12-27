`include "deep_defs.svh"
module deep (
  input  logic clk,
  input  logic d,
  output logic q
);
  localparam int LAT = `DEEP_LATENCY;
  assign q = d;
endmodule
