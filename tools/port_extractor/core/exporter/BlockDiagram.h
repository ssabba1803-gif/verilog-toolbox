#pragma once
#include <string>
#include "../types/ModuleInfo.h"

namespace vpe {

// 이미 추출된 포트 행(ModuleInfo.ports)만으로 4:3(720x540) LG 스타일 블록도를
// 만든다. 재파싱 없이 메모리 구조체만 읽는다. instanceName은 헤더의 inst 표시.
std::string buildBlockDiagramSvg(const ModuleInfo& module,
                                 const std::string& instanceName = "");

}  // namespace vpe
