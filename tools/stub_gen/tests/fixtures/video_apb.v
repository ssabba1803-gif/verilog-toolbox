// Test fixture: APB slave + video data pipeline
module video_apb #(
  parameter WIDTH = 16,
  parameter DATA_W = 8
) (
  input  wire              clk,
  input  wire              rst_n,
  // APB slave
  input  wire              psel,
  input  wire              penable,
  input  wire              pwrite,
  input  wire [7:0]        paddr,
  input  wire [31:0]       pwdata,
  output wire              pready,
  output reg  [31:0]       prdata,
  output wire              pslverr,
  // video
  input  wire [DATA_W-1:0] data_i,
  output wire [DATA_W-1:0] data_o,
  input  wire              de_i,
  output wire              de_o,
  input  wire [7:0]        rgb_i,
  output wire [7:0]        rgb_o,
  output wire [WIDTH+1:0]  status_o
);
  // internal logic that must be removed
  wire unused_w;
  assign pready = psel & penable;
  always @(posedge clk or negedge rst_n) begin
    if (!rst_n) prdata <= 32'b0;
    else prdata <= pwdata;
  end
endmodule
