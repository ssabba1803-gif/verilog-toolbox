#pragma once
#include <map>
#include <string>
#include <vector>

namespace vpe {
struct ExtractConfig {
  std::vector<std::string> inputFiles;
  std::vector<std::string> topModules;
  std::map<std::string, std::string> defines;
  std::map<std::string, long long> parameterOverrides;
  std::string outputDir;
  // 폴더 일괄 추출에서만 true: .sv 확장자도 Verilog-2005 검사로 추출한다.
  bool allowSvExtension = false;
  // 폴더 일괄 추출에서 폴더 안 .vh/.svh가 있는 폴더들을 자동 include 경로로 넘긴다.
  std::vector<std::string> extraIncludeDirs;
  // 선택 항목: Top Verilog 파일(.v/.sv). 비면 기존 3열 추출 그대로.
  std::string topFile;
  // 같은 모듈이 Top에 여러 번 인스턴스일 때 고른 인스턴스 경로(모듈명 -> 경로).
  std::map<std::string, std::string> topInstanceChoice;
};
}  // namespace vpe
