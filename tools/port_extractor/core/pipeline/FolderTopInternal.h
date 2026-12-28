#pragma once
#include <map>
#include <string>
#include <vector>
#include "FolderTop.h"
#include "../types/RawModule.h"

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
  std::vector<RawModule> modules;                 // 해석된 모든 모듈·포트
};

FolderTopRaw scanFolderRoots(const std::vector<std::string>& inputs,
                             const std::vector<std::string>& includeDirs,
                             const ExtractConfig& baseCfg,
                             const std::string& tempBase);
// 원시 모듈 목록을 파일별 포트 목록(FolderModulePorts)으로 옮긴다.
void buildFolderModulePorts(const FolderTopRaw& raw,
                            const ExtractConfig& cfg, FolderTopPlan& plan);
}  // namespace vpe
