module mem_fpga (
  input  logic       clk,
  input  logic [7:0] wdata,
  output logic [7:0] rdata
);
  assign rdata = wdata;
endmodule
