#pragma once
#include <map>
#include <string>
#include <vector>
#include "../types/PortInfo.h"
#include "types/ExtractConfig.h"

namespace vpe {
// Top 최상위 모듈 아래 직계 자식 인스턴스 하나.
struct FolderTopInstance {
  std::string moduleName;    // 인스턴스된 서브모듈 이름
  std::string instancePath;  // Top 기준 경로 (u_ch0, g_ch[0].u_rep)
  std::string sourceFile;    // 서브모듈 정의 파일(원본 경로)
  int line = 0;
};

// Top 후보 모듈 하나.
struct FolderTopCandidate {
  std::string moduleName;
  std::string sourceFile;
  int childCount = 0;  // Top으로 볼 때 직계 자식 인스턴스 수
};

// 폴더 스캔의 같은 slang 해석 결과에서 뽑은 모듈 하나의 포트 목록.
struct FolderModulePorts {
  std::string file;        // 모듈 정의 원본 파일 경로
  std::string moduleName;
  bool topLevel = false;   // 파일 안에서 인스턴스되지 않은 최상위 모듈
  std::vector<PortInfo> ports;
};

// 폴더 안 모듈·인스턴스 해석 결과.
struct FolderTopPlan {
  bool ok = false;
  std::string error;
  std::string topModule;  // 선택된 Top 모듈명. 빈 값이면 미사용
  std::string topFile;
  std::vector<FolderTopCandidate> candidates;  // 하위 많은 순
  std::vector<FolderTopInstance> instances;    // 직계 자식 인스턴스
  std::map<std::string, std::string> moduleFile;  // 모듈명 -> 파일
  std::vector<FolderModulePorts> modulePorts;     // 파일별 블록도 재료
};

// 폴더의 .v/.sv 파일을 한 번에 해석해 Top 후보와(wantTop이 비면 자동
// 선택) 그 Top의 직계 자식 인스턴스를 찾는다. 실패해도 예외 없이 ok=false.
FolderTopPlan analyzeFolderTop(const std::vector<std::string>& inputs,
                               const std::vector<std::string>& includeDirs,
                               const ExtractConfig& baseCfg,
                               const std::string& tempBase,
                               const std::string& wantTop);
}  // namespace vpe
