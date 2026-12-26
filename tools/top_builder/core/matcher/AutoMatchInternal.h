#pragma once
#include <QString>
#include <QVector>
#include "types/TopModel.h"

namespace top {
namespace matchdetail {

struct RowRef {
  int mod = 0;
  int row = 0;
};

// 그룹의 연결 타입(wire/input/output)을 정한다.
// 모호하면 빈 문자열이 아니고 사람이 읽을 이유를 돌려준다.
QString classifyGroup(const QVector<RowRef>& refs,
                      const QVector<ModuleSource>& modules, QString& type);

}  // namespace matchdetail
}  // namespace top
