#pragma once
#include <QString>
#include <QVector>
#include "types/TopError.h"
#include "types/TopModel.h"

namespace top {

struct ScanResult {
  // 인식된 파일(번호 오름차순 → 같으면 이름순), 그다음 미인식 파일(이름순).
  QVector<FoundFile> files;
  QVector<SourceError> errors;  // su 번호 중복 같은 폴더 단위 오류
};

// 폴더에서 .xlsx 파일을 찾아 파일명 규칙(su<숫자>_<모듈명>.xlsx)으로 나눈다.
ScanResult scanFolder(const QString& folderPath);

}  // namespace top
