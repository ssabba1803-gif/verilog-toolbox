module mid (
  input  logic       clk,
  input  logic       rst_n,
  input  logic [3:0] i_req,
  output logic [3:0] o_irq,
  output logic       o_busy
);
  leaf u_leaf (.i_x(i_req), .o_y(o_irq), .o_b(o_busy));
endmodule
