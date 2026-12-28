#pragma once

namespace tlinkfixture {
// Top Net Name / Top Type 회귀 테스트용 공통 서브 모듈.
inline const char* kSub =
    "module sub (\n"
    "  input  wire clk,\n"
    "  input  wire [7:0] din,\n"
    "  output reg  [7:0] dout,\n"
    "  inout  wire pad,\n"
    "  input  wire en,\n"
    "  input  wire spare\n);\nendmodule\n";

// input/output/inout/wire/슬라이스/상수/미연결을 한 번에 담은 Top.
inline const char* kTop =
    "module top (\n"
    "  input  wire clk_sys,\n"
    "  input  wire [7:0] w_data,\n"
    "  output wire [7:0] r_data,\n"
    "  inout  wire io_pad\n);\n"
    "  wire [7:0] mid;\n"
    "  sub u_sub (\n"
    "    .clk(clk_sys),\n"
    "    .din(w_data[7:0]),\n"
    "    .dout(mid),\n"
    "    .pad(io_pad),\n"
    "    .en(1'b0),\n"
    "    .spare()\n"
    "  );\n"
    "endmodule\n";
}  // namespace tlinkfixture
