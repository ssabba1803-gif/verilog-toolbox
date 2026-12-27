module sample_dut #(
  parameter WIDTH = 8
) (
  input  wire              clk,
  input  wire              rst_n,
  input  wire [WIDTH-1:0]  din,
  input  wire              en,
  output wire [WIDTH-1:0]  dout
);
  assign dout = en ? din : {WIDTH{1'b0}};
endmodule
