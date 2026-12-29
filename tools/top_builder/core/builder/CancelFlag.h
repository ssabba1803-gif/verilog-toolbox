#pragma once
#include <atomic>

namespace top {

// 백그라운드 파이프라인 작업의 협조적 취소 플래그.
using CancelFlag = std::atomic<bool>;

inline bool cancelRequested(const CancelFlag* flag) {
  return flag != nullptr && flag->load();
}

}  // namespace top
