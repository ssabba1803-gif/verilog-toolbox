#pragma once
#include "../types/ProgressTypes.h"

namespace hv {

// slang 단계에서 진행 이벤트 하나를 보낸다(세부 문구·개수 포함).
void slangPhase(const ExtractCallbacks* cb, ProgressStage stage,
                const std::string& detail, int modules = 0,
                int instances = 0);
bool slangCancelled(const ExtractCallbacks* cb);
// 인스턴스 계층 순회 중 노드 수를 주기적으로 알린다.
void slangNodes(const ExtractCallbacks* cb, int instances);

}  // namespace hv
