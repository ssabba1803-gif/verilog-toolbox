#pragma once
#include <QString>

namespace mem {

// 5종 예시가 든 템플릿 .xlsx(Memory Config / Ports / Examples)를 저장한다.
bool writeTemplateXlsx(const QString& path, QString& error);

}  // namespace mem
