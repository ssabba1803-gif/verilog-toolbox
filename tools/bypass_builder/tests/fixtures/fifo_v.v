module fifo_v #(
  parameter WIDTH = 8,
  parameter AW = $clog2(WIDTH)
) (
  input  wire              clk,
  input  wire              rst_n,
  input  wire [WIDTH-1:0]  din,
  input  wire [3:0]        mode,
  output wire [WIDTH-1:0]  dout,
  output wire              PREADY,
  output wire [AW-1:0]     addr
);
  assign dout = din;
  assign addr = {AW{1'b0}};
endmodule
