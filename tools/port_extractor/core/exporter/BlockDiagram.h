#pragma once
#include <string>
#include "../types/ModuleInfo.h"

namespace vpe {

// 미리보기 전용 강조 옵션(PPT 복사 기본값은 강조 없음).
struct BlockDiagramOptions {
  int activePort = -1;        // 선택한 표 행의 포트(0-based)
  bool showWarnings = false;  // 점검 포트 경고 배지 표시
};

// 이미 추출된 포트 행(ModuleInfo.ports)만으로 4:3(720x540) 블록도를
// 만든다. 재파싱 없이 메모리 구조체만 읽는다. instanceName은 헤더의 inst 표시.
std::string buildBlockDiagramSvg(
    const ModuleInfo& module, const std::string& instanceName = "",
    const BlockDiagramOptions& opt = BlockDiagramOptions());

}  // namespace vpe
