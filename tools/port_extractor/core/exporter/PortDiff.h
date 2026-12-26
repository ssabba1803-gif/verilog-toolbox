#pragma once
#include <string>
#include <vector>
#include "../types/ChangeEntry.h"
#include "../types/ModuleInfo.h"

namespace vpe {

struct PortDiffSummary {
  int added = 0;
  int removed = 0;
  int widthChanged = 0;
  int directionChanged = 0;

  int total() const {
    return added + removed + widthChanged + directionChanged;
  }
};

struct PortDiffResult {
  bool ok = false;
  std::string error;
  std::string oldModule;
  std::string newModule;
  int oldPortCount = 0;
  int newPortCount = 0;
  std::vector<ChangeEntry> changes;
  PortDiffSummary summary;
};

// 이미 추출한 두 모듈의 포트를 비교한다(순수 비교, 프론트엔드 불필요).
PortDiffResult diffModulePorts(const ModuleInfo& oldMod,
                               const ModuleInfo& newMod);

// 이전 .v와 새 .v의 최상위 모듈 포트를 비교한다(기존 DiffEngine 재사용).
// 포트 이름 기준으로 비교하므로 모듈명이 바뀌어도 포트는 짝지어 진다.
PortDiffResult diffPortFiles(const std::string& oldPath,
                             const std::string& newPath,
                             const std::string& tempBase);

// "+" / "-" / "~" / "!" 기호를 돌려준다.
std::string diffChangeMark(ChangeKind kind);

// 변경 항목만 TSV(탭 구분)와 인라인 CSS HTML 표로 내보낸다.
std::string encodeDiffTsv(const PortDiffResult& diff);
std::string encodeDiffHtml(const PortDiffResult& diff);

}  // namespace vpe
