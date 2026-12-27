module top (
  input  logic       clk,
  input  logic [7:0] wdata,
  output logic [7:0] rdata
);
`ifdef FPGA_MEM
  mem_fpga u_mem (.clk(clk), .wdata(wdata), .rdata(rdata));
`else
  mem_sim u_mem (.clk(clk), .wdata(wdata), .rdata(rdata));
`endif
endmodule
