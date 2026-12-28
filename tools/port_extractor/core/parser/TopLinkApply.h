#pragma once
#include <map>
#include <string>
#include "../types/ExtractResult.h"
#include "../types/ModuleInfo.h"
#include "../types/TopLinkTypes.h"

namespace vpe {
// link의 selected 인스턴스 연결을 모듈 포트의 topNetName/topType에 반영한다.
void applyTopLink(const ModuleTopLink& link, ModuleInfo& module);
// choices(모듈명 -> 인스턴스 경로)를 골라 selected를 정하고 반영한다.
void selectAndApplyTop(ExtractResult& res,
                       const std::map<std::string, std::string>& choices);
}  // namespace vpe
