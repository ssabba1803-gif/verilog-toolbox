#pragma once
#include <QMap>
#include <QString>
#include "builder/CancelFlag.h"
#include "builder/InstanceOptions.h"
#include "types/BuildResult.h"
#include "types/RowEdit.h"

namespace top {

struct ParallelReadStats {
  int fileCount = 0;    // 읽기를 시도한 su*.xlsx 수
  int threadCount = 1;  // 병렬 파싱에 쓴 스레드 수
  bool cancelled = false;
};

// 폴더의 su*.xlsx들을 QThreadPool로 병렬 파싱한 뒤 조립·검증·코드 생성까지
// 수행한다. cancel이 켜지면 남은 파일 읽기를 건너뛰고 cancelled=true로 끝낸다.
BuildResult buildFromFolderParallel(
    const QString& folderPath, const QString& topName,
    const QMap<QString, InstanceOptions>& opts,
    const RowEditMap& edits, const CancelFlag* cancel = nullptr,
    ParallelReadStats* stats = nullptr);

}  // namespace top
