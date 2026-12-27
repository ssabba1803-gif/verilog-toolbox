#pragma once
#include <string>
#include "SliceRange.h"

namespace sig {

// 사용자가 입력한 "irq_pending" 또는 "irq_pending[3:0]" 요청.
struct SignalQuery {
  bool ok = false;
  std::string name;   // 넷 이름
  SliceRange slice;   // 요청한 비트 범위 (없으면 present=false)
};

SignalQuery parseSignalQuery(const std::string& text);
std::string displaySignal(const SignalQuery& q);  // "irq_pending [3:0]"

}  // namespace sig
