#pragma once
#include <QVector>
#include "types/TopError.h"
#include "types/TopModel.h"

namespace top {

// su<숫자>_<모듈명>.xlsx 하나를 읽어 ModuleSource와 행 오류를 돌려준다.
// 파일 열기·시트·헤더 같은 파일 단위 오류면 false를 돌려주고 errors에 담는다.
// allowBlankTop이 true면 Top Net Name/Top Type이 둘 다 빈 행을 자동 매칭
// 후보(autoFill)로 받아 들인다.
bool readModuleWorkbook(const FoundFile& file, ModuleSource& out,
                        QVector<SourceError>& errors,
                        bool allowBlankTop = false);

}  // namespace top
