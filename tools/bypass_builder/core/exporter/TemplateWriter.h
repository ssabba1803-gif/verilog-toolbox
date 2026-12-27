#pragma once
#include <QString>
#include "types/BypassTypes.h"

namespace bypass {

// 6열 Bypass 템플릿 .xlsx를 저장한다.
// design이 nullptr이면 헤더만 있는 빈 양식, 아니면 포트 목록이 채워진 양식.
bool writeTemplateXlsx(const QString& path, const Design* design,
                       QString& error);

}  // namespace bypass
