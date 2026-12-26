#pragma once
#include <QStringList>
#include <QVector>
#include "types/NetInfo.h"
#include "types/TopError.h"
#include "types/TopModel.h"

namespace top {

// validateNets 결과: 검증된 네트 목록(처음 나온 순서)과 사용된 파라미터.
struct NetCheckOutput {
  QVector<NetInfo> nets;
  QStringList params;
};

// 모든 모듈 행을 모아 동일 Top Net Name 연결 규칙을 검사한다.
NetCheckOutput validateNets(const QVector<ModuleSource>& modules,
                            QVector<SourceError>& errors);

}  // namespace top
