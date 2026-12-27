module leaf #(parameter int W = 8) (
  input  logic         clk,
  input  logic [W-1:0] d,
  output logic [W-1:0] q
);
  assign q = d;
endmodule
