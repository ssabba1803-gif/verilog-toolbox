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
  // --out FILE.xlsx로 지정한 저장 파일 이름(확장자 없음). 비면 자동.
  std::string outputName;
  // 폴더 일괄 추출에서만 true: .sv 확장자도 Verilog-2005 검사로 추출한다.
  bool allowSvExtension = false;
  // 폴더 일괄 추출에서 폴더 안 .vh/.svh가 있는 폴더들을 자동 include 경로로 넘긴다.
  std::vector<std::string> extraIncludeDirs;
  // 선택 항목: Top Verilog 파일(.v/.sv). 비면 기존 3열 추출 그대로.
  std::string topFile;
  // 같은 모듈이 Top에 여러 번 인스턴스일 때 고른 인스턴스 경로(모듈명 -> 경로).
  std::map<std::string, std::string> topInstanceChoice;
  // 폴더 Top 매칭: Top 파일이 인스턴스한 다른 서브모듈 파일들(같이 파싱).
  std::vector<std::string> topSupportFiles;
};
}  // namespace vpe
