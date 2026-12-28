#pragma once
#include <QString>

namespace toolbox {
// 한국어 진단 메시지(우리 코드가 만든 진단)를 원인 분류로 바꾼다.
inline QString koreanDiagCauseKo(const QString& hay) {
  if (hay.contains(QStringLiteral("폭 미정")) ||
      hay.contains(QStringLiteral("폭 계산 오류")) ||
      hay.contains(QStringLiteral("폭을 숫자로"))) {
    return QStringLiteral("비트 폭을 확정하지 못했습니다.");
  }
  if (hay.contains(QStringLiteral("중복 포트"))) {
    return QStringLiteral("같은 이름의 포트가 중복 선언되었습니다.");
  }
  if (hay.contains(QStringLiteral("빈 파일"))) {
    return QStringLiteral("파일이 비어 있습니다.");
  }
  if (hay.contains(QStringLiteral("방향 선언 누락"))) {
    return QStringLiteral("포트 방향(input/output/inout)이 빠졌습니다.");
  }
  if (hay.contains(QStringLiteral("지정한 모듈을 찾지 못함")) ||
      hay.contains(QStringLiteral("module 선언을 찾지 못했습니다"))) {
    return QStringLiteral("모듈 선언을 찾지 못했습니다.");
  }
  return QString();
}
}  // namespace toolbox
