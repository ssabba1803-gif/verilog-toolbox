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
};
}  // namespace vpe
