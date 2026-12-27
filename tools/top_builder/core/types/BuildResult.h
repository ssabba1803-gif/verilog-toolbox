#pragma once
#include <QString>
#include <QStringList>
#include <QVector>
#include "types/LintWarning.h"
#include "types/NetInfo.h"
#include "types/TopError.h"
#include "types/TopModel.h"

namespace top {

// 폴더 스캔 → Excel 읽기 → 연결 검증 → .v 생성까지의 결과 묶음.
struct BuildResult {
  bool ok = false;
  QString folderPath;
  QVector<FoundFile> files;
  QVector<SourceError> errors;
  QVector<ModuleSource> modules;
  QVector<ModuleSource> sources;  // 편집 반영 후 파일별 원본 행(연결 점검용)
  QVector<NetInfo> nets;
  QStringList params;
  QString code;
  int portCount = 0;
  int wireCount = 0;
  int instanceCount = 0;
  QVector<LintWarning> warnings;
};

}  // namespace top
