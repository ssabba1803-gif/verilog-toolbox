#pragma once
#include <QString>
#include "types/RtlDesign.h"

namespace apb {

// 레지스터 사양 문서(.html 인쇄용 라이트 표 / .md 표)를 만든다.
// 워드 바이트 오프셋, 리틀 엔디언 바이트 레인 규칙, 비트 범위, 신호명,
// 방향/내부 REG_*, Read Only, 초기값을 모두 담고 특수문자를 이스케이프한다.
class SpecDocGenerator {
 public:
  static QString generateHtml(const RtlDesign& design,
                              const QString& moduleName);
  static QString generateMarkdown(const RtlDesign& design,
                                  const QString& moduleName);
};

}  // namespace apb
