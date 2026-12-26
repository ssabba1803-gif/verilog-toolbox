module hostile_ident (
  input [7:0] module_bus,   // 이름에 module 포함
  output [3:0] Priority,
  input [15:0] INT,
  output [0:0] single_bit,
  input [0:7] rev_range
);
endmodule
