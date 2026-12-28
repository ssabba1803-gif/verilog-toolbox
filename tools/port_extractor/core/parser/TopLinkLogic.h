#pragma once
#ifdef VPE_HAS_SLANG
#include <map>
#include <string>
#include <vector>
#include <slang/ast/symbols/InstanceSymbols.h>
#include <slang/text/SourceManager.h>
#include "TopLinkSlang.h"

namespace vpe {
namespace toplogic {

// 한 assign/always 안에서 읽은 넷 참조(1-hop 별칭 체인용).
struct ReadRef {
  std::string symPath;
  std::string text;  // 예: reg[4]
  int lo = -1;
  int hi = -1;
};

// Top 본문 로직에서 찾은 구동·읽기 기록 하나(추후 assign_top 추출에도 재사용).
struct Finding {
  std::string kind;     // assign | ff | comb | read
  std::string srcKind;  // read일 때: assign | ff | comb
  std::string file;     // 원본 파일 경로
  std::string fileBase; // 표시용 파일명
  bool topFile = true;
  int line = 0;
  int endLine = 0;
  std::string symPath;  // 기호 전체 경로(예: top.en_test)
  std::string netName;  // 상대 이름(슬라이스 제외, 예: en_test)
  std::string bitsText; // 예: [4]
  int lo = -1;
  int hi = -1;
  std::string headText;  // always @(posedge clk) / always_comb / assign
  std::string exprText;  // 예: en_test = reg[4]
  std::vector<ReadRef> reads;
};

// 넷 기호 경로별 로직 기록 모음.
struct Db {
  std::map<std::string, std::vector<Finding>> byPath;
  std::vector<std::string> topPorts;
};

// Top 본문의 assign·always·always_ff·always_comb를 slang으로 순회해 기록한다.
Db collectLogic(const slang::ast::InstanceSymbol& root,
                const slang::SourceManager& sm, const TopSlangRequest& req);

}  // namespace toplogic
}  // namespace vpe
#endif
