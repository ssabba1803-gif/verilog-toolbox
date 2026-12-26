#pragma once
#include <QString>
#include <QStringList>

namespace top {

// Ports 시트 이름을 고른다: "Ports"가 있으면 그것, 없으면 "Ports_*" 중
// 이름순 첫 번째. 둘 다 없으면 빈 문자열.
QString pickPortsSheet(const QStringList& names);

}  // namespace top
