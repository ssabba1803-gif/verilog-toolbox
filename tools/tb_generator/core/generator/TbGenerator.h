#pragma once
#include <QString>
#include "types/TbTypes.h"

namespace tb {

// 포트 목록(TbDesign)으로 순수 Verilog-2001 테스트벤치 스켈레톤을 만든다.
class TbGenerator {
 public:
  static TbGenResult generate(const TbDesign& design,
                              const TbGenOptions& options);
  // 린트 확인용 최소 DUT 껍데기(같은 포트·파라미터). 실제 설계를 대신하지
  // 않으며 verilog-lint 테스트에서 테스트벤치 문법 검증에만 쓴다.
  static QString buildStub(const TbDesign& design);
};

}  // namespace tb
