// /* line comment hides block open
module comment_traps2 (
  input [7:0] a,     /* output reg bad; */
  output y           // input [7:0] fake;
);
  // input [7:0] fake2;
  /* // */
  initial $display("endmodule");
  /* output [7:0] fake3; // still comment */
endmodule
