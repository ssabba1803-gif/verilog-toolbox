#pragma once
#include <QMap>
#include <QString>
#include <QVector>
#include "builder/InstanceOptions.h"
#include "types/BuildResult.h"
#include "types/RowEdit.h"

namespace top {

// 스캔·Excel 읽기 결과(defs)를 받아 편집 반영·검증·Top 코드 생성까지 마친다.
// buildFromFolder(순차)와 buildFromFolderParallel(병렬)이 함께 쓴다.
BuildResult assembleBuild(BuildResult res,
                          const QVector<ModuleSource>& defs,
                          const QString& topName,
                          const QMap<QString, InstanceOptions>& opts,
                          const RowEditMap& edits);

}  // namespace top
