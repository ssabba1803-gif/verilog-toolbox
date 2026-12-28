#pragma once
#include <map>
#include <string>
#include <vector>
#include "../types/Diagnostic.h"
#include "../types/ExtractConfig.h"
#include "SourceReader.h"

namespace vpe {
struct PreparedInputs {
  bool ok = true;
  std::vector<SourceText> sources;
  std::vector<std::string> utf8Files;
  std::map<std::string, std::string> defines;      // 사용자 지정 define(원문)
  std::map<std::string, std::string> autoDefines;  // 소스·헤더의 `define 값
  std::vector<std::string> includeDirs;            // slang에 넘길 폴더
  std::map<std::string, std::string> utf8ToOriginal;
  std::map<std::string, std::string> sourceByOrig;     // 경로 -> 정규화 텍스트
  std::map<std::string, std::string> headerTexts;      // 해석된 헤더 텍스트
  std::string tempDir;
  std::vector<Diagnostic> diagnostics;
};

PreparedInputs prepareInputs(const ExtractConfig& cfg,
                             const std::string& tempRoot);
void cleanupPrepared(const PreparedInputs& prep);
}  // namespace vpe
