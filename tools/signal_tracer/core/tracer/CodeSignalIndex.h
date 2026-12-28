#pragma once
#include <string>
#include <vector>

namespace sig {

// 코드 한 줄의 토큰 조각. signal이 비면 일반 텍스트, 차면 신호 인덱스 일치.
struct CodeSeg {
  std::string text;
  std::string signal;
};

struct CodeLine {
  int number = 1;
  std::vector<CodeSeg> segs;
  bool truncated = false;
};

struct CodeView {
  std::vector<CodeLine> lines;
  int totalLines = 0;
  bool truncated = false;
};

// 신호 인덱스(신호명 목록)로 Verilog 원문을 줄·토큰으로 나눈다.
// maxLines·maxCols > 0이면 큰 파일을 안전하게 자르고 truncated를 세운다.
CodeView buildCodeView(const std::string& text,
                       const std::vector<std::string>& signalNames,
                       int maxLines, int maxCols);

// 토큰이 신호 인덱스에 정확히 있는지(부분 문자열 아님) 확인한다.
bool isSignalName(const std::string& token,
                  const std::vector<std::string>& signalNames);

}  // namespace sig
