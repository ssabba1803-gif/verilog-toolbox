module mid #(parameter int N = 2) (
  input  logic       clk,
  input  logic [7:0] d,
  output logic [7:0] q
);
  generate
    if (N > 1) begin : gen_if
      leaf #(.W(8)) u_if_leaf (.clk(clk), .d(d), .q());
    end
    for (genvar i = 0; i < N; i++) begin : gen_loop
      leaf #(.W(8)) u_l (.clk(clk), .d(d + i), .q());
    end
  endgenerate
  assign q = d;
endmodule
