#pragma once
#include <cstddef>
#include <string_view>

// 도구마다 복제하던 Verilog/SystemVerilog 예약어 목록을 한 곳에 모은다.
// 기존 도구별 집합은 조금씩 달랐으므로 동작을 그대로 유지한다.
namespace toolbox {

// IEEE 1364-2001/2005 Verilog 예약어 전체(124개, uwire·notif1 포함).
inline constexpr std::string_view kVerilog2001Keywords =
    " always and assign automatic begin buf bufif0 bufif1 case casex casez "
    " cell cmos config deassign default defparam design disable edge else "
    " end endcase endconfig endfunction endgenerate endmodule endprimitive "
    " endspecify endtable endtask event for force forever fork function "
    " generate genvar highz0 highz1 if ifnone incdir include initial inout "
    " input instance integer join large liblist library localparam "
    " macromodule medium module nand negedge nmos nor noshowcancelled not "
    " notif0 notif1 or output parameter pmos posedge primitive pull0 pull1 "
    " pulldown pullup pulsestyle_onevent pulsestyle_ondetect rcmos real "
    " realtime reg release repeat rnmos rpmos rtran rtranif0 rtranif1 "
    " scalared showcancelled signed small specify specparam strong0 strong1 "
    " supply0 supply1 table task time tran tranif0 tranif1 tri tri0 tri1 "
    " triand trior trireg unsigned use uwire vectored wait wand weak0 weak1 "
    " while wire wor xnor xor ";

// APB Reg Generator가 모듈·신호 이름에 추가로 금지하는 SV 단어(34개).
inline constexpr std::string_view kApbSvGuardKeywords =
    " bit byte chandle class const do enum export final import int "
    " interface logic longint modport new package priority ref return "
    " shortint shortreal static string struct super this typedef unique "
    " virtual void always_comb always_ff always_latch ";

// Port Extractor preflight가 거부하는 SystemVerilog 전용 키워드(66개).
inline constexpr std::string_view kSystemVerilogKeywords =
    " logic bit byte shortint longint int shortreal chandle string "
    " interface endinterface modport typedef struct union enum class "
    " endclass package endpackage import export program endprogram clocking "
    " endclocking property endproperty sequence endsequence always_ff "
    " always_comb always_latch rand randc constraint void ref var const "
    " packed tagged virtual pure extern foreach inside unique priority "
    " final do return break continue assert assume cover covergroup "
    " coverpoint randcase randsequence checker endchecker timeunit "
    " timeprecision wait_order ";

// 공백으로 구분된 목록에 word와 정확히 같은 단어가 있는지 본다.
inline bool keywordListHas(std::string_view list, std::string_view word) {
  if (word.empty()) { return false; }
  size_t pos = 0;
  while (true) {
    const size_t at = list.find(word, pos);
    if (at == std::string_view::npos) { return false; }
    const bool left = at > 0 && list[at - 1] == ' ';
    const size_t end = at + word.size();
    const bool right = end < list.size() && list[end] == ' ';
    if (left && right) { return true; }
    pos = at + 1;
  }
}

// Top Builder: 순수 Verilog-2001/2005 예약어.
inline bool isVerilogKeyword(std::string_view word) {
  return keywordListHas(kVerilog2001Keywords, word);
}

// APB Reg Generator: 기존 목록 그대로(uwire 없음 + SV guard 34개).
inline bool isApbReservedKeyword(std::string_view word) {
  if (keywordListHas(kApbSvGuardKeywords, word)) { return true; }
  return word != "uwire" && isVerilogKeyword(word);
}

// Mem Wrapper: 기존 목록 그대로(uwire·notif1 없음).
inline bool isMemReservedKeyword(std::string_view word) {
  if (word == "uwire" || word == "notif1") { return false; }
  return isVerilogKeyword(word);
}

// Port Extractor: SystemVerilog 전용 키워드.
inline bool isSystemVerilogKeyword(std::string_view word) {
  return keywordListHas(kSystemVerilogKeywords, word);
}

}  // namespace toolbox
