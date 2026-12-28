#pragma once
#include <map>
#include <string>
#include <vector>
#include "../types/TopLinkTypes.h"
#ifdef VPE_HAS_SLANG
#include <slang/ast/symbols/InstanceSymbols.h>
#endif

namespace vpe {
namespace topconcat {

// Top 선언 하나의 비트 폭 정보. range는 [hi:lo] 또는 [i] 표기.
struct DeclInfo {
  std::string range;
  int width = 0;
  bool ok = false;
  std::string type;  // wire | reg
};
using DeclMap = std::map<std::string, DeclInfo>;

// 연접 분해 중 나온 비차단 경고 문장.
struct Issue {
  std::string message;
  std::string hint;
};

bool looksLikeConcat(const std::string& raw);
bool hasBalancedBraces(const std::string& text);
std::vector<std::string> splitItems(const std::string& raw);

// 연접 항목 하나의 해석 결과.
struct ParsedItem {
  std::string kind;  // signal | const | skip
  std::string name;  // 신호 이름 또는 상수 원문
  std::string netBits;
  int width = 0;
  bool widthKnown = false;
  std::string source;  // 명시 | 선언 | 상수
  std::string type;    // wire | reg | const
  std::string warning;
  std::string hint;
};

ParsedItem parseItem(const std::string& raw, const DeclMap& decls);

// 연접 원문을 항목으로 나눠 Port Bits(MSB부터)와 Net Bits를 채운다.
void buildConcat(const std::string& raw, const std::string& portName,
                 int portWidth, const DeclMap& decls,
                 std::vector<TopConcatItem>& items,
                 std::vector<Issue>& issues);

#ifdef VPE_HAS_SLANG
// Top 본문 선언(wire/reg/port)의 비트 범위를 모은다.
DeclMap collectTopDecls(const slang::ast::InstanceBodySymbol& body);
#endif
}  // namespace topconcat
}  // namespace vpe
