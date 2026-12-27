module leaf (
  input  logic [3:0] i_x,
  output logic [3:0] o_y,
  output logic       o_b
);
  assign o_y = i_x;
  assign o_b = |i_x;
endmodule
