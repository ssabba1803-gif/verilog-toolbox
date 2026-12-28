#pragma once
#include <map>
#include <string>
#include <vector>
#include "FolderTop.h"

namespace vpe {
// 폴더 전체 Verilog를 한 번 해석한 원시 결과(Top 후보 정렬 전).
struct FolderTopRoot {
  std::string moduleName;
  std::string file;
  int line = 0;
  std::vector<FolderTopInstance> children;  // 직계 자식 인스턴스
};

struct FolderTopRaw {
  bool ok = false;
  std::string error;
  std::map<std::string, std::string> moduleFile;  // 모듈명 -> 파일
  std::vector<FolderTopRoot> roots;               // 미인스턴스 최상위 모듈
};

FolderTopRaw scanFolderRoots(const std::vector<std::string>& inputs,
                             const std::vector<std::string>& includeDirs,
                             const ExtractConfig& baseCfg,
                             const std::string& tempBase);
}  // namespace vpe
