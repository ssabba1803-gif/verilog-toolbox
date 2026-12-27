#pragma once
#include <QString>
#include <QVector>
#include "types/MemTypes.h"

namespace mem {

// Role 폭 종류: 1비트 제어 / 주소(Addr Width) / 데이터(Width).
enum class WidthKind { One, Addr, Data };

struct RoleDef {
  const char* name;
  const char* dir;
  WidthKind widthKind;
  bool required;
};

// 메모리 종류별 Role/IP Port 정의(표 순서 = 기본 자동 매핑 순서).
const QVector<RoleDef>& rolesFor(const QString& memoryType);

bool memoryTypeKnown(const QString& memoryType);

bool findRole(const QVector<RoleDef>& roles, const QString& name,
              RoleDef& out);

int expectedWidth(const RoleDef& r, int addrWidth, int dataWidth);

// "clka, ena, wea, ..." 처럼 사용 가능한 Role 목록 한 줄.
QString roleListText(const QVector<RoleDef>& roles);

// Role 이름으로 매핑된 포트를 찾는다. 없으면 nullptr.
const MemPort* portForRole(const QVector<MemPort>& ports,
                           const QString& role);

}  // namespace mem
