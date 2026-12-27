#pragma once
#include <QString>
#include <QVector>
#include "types/BypassTypes.h"

namespace bypass {

// .v 파일 하나를 기존 vpe_core 파서로 분석해 포트·파라미터·헤더 원문을 얻는다.
bool parseVerilogFile(const QString& path, Design& out,
                      QVector<SourceError>& errors);

}  // namespace bypass
