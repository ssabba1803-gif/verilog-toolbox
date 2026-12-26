#pragma once
#include <QString>
#include "types/RtlDesign.h"

namespace apb {

// 순수 C99 헤더(.h): 모듈 베이스 상대 APB 워드 바이트 오프셋과 각
// 레지스터/신호의 _ADDR, _SHIFT, _MASK, _INIT, _RO 매크로를 만든다.
// 리틀 엔디언 바이트 레인(addr 0~3 = AA,BB,CC,DD <-> 0xDDCCBBAA)과
// input 신호의 빅엔디언 2주소 조립 규칙을 그대로 반영한다.
class CHeaderGenerator {
 public:
  static QString generate(const RtlDesign& design,
                          const QString& moduleName);
};

}  // namespace apb
