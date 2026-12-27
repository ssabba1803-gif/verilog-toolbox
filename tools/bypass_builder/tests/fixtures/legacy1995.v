// 1995 style non-ANSI port list
module legacy1995 (clk, rst_n, data_in, data_out, valid, pready);
  input clk;
  input rst_n;
  input [7:0] data_in;
  output [7:0] data_out;
  output valid;
  output pready;
  reg [7:0] data_out;
endmodule
