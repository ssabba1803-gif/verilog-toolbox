#pragma once

namespace twirefixture {
// Connected To 회귀 테스트용 서브 모듈(단일·슬라이스·비연결 포트).
inline const char* kLeaf =
    "module leaf (\n"
    "  input wire a,\n"
    "  output wire y,\n"
    "  input wire [3:0] a4,\n"
    "  output wire [3:0] y4,\n"
    "  inout wire p,\n"
    "  input wire c\n"
    ");\n"
    "endmodule\n";
}  // namespace twirefixture
