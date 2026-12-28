#pragma once
#include <string>
#include "../parser/Frontend.h"

namespace vpe {
// Port Extractor는 포트 추출에 필요한 진단만 사용자에게 보여 준다.
// 모듈 본문 내부(assign/always/case/하위 인스턴스 연결)의 분석·린트 경고와
// 정의되지 않은 하위 모듈 인스턴스는 포트 표에 영향이 없어 버린다.
bool isPortIrrelevantSlangDiag(const RawDiagnostic& raw);
}  // namespace vpe
