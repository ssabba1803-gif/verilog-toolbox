#pragma once
#include <QString>
#include <QVector>
#include "types/NetInfo.h"

namespace top {

// Top 모듈의 최종 포트 목록으로 주석 처리된 안전한 SDC/XDC 제약 템플릿
// 초안을 만든다. 실제 타이밍 수치는 임의로 정하지 않고 <TODO: ...>
// 자리표시자로 남긴다. xdc가 true면 FPGA 패키지 핀 항목을 덧붙인다.
QString buildConstraintDraft(const QString& topName,
                             const QVector<NetInfo>& nets, bool xdc);

}  // namespace top
