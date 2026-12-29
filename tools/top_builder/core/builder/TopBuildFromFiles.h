#pragma once
#include <QStringList>
#include "types/BuildResult.h"

namespace top {

// su<숫자>_<모듈명>.xlsx 파일 목록(폴더 스캔 없이)에서 Top을 조립한다.
// buildFromFolder와 같은 검증·생성 파이프라인을 쓰며, 인식 불가 파일명·
// su 번호 중복은 오류로 돌려준다.
BuildResult buildFromExcelFiles(const QStringList& filePaths,
                                const QString& topName);

}  // namespace top
