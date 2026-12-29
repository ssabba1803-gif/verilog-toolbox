#pragma once
#include <QHash>
#include <QPair>
#include <QString>
#include <QStringList>
#include <QVector>
#include "types/NetInfo.h"

namespace top {
namespace gen {

// 정렬 출력 한 줄. raw=true면 지시문(`ifdef 등)으로 그대로 내보낸다.
struct OutLine {
  QString code;
  QString comment;
  bool raw = false;
};

// 코드 줄의 주석 시작 열을 맞춰 "  // 주석"을 붙인다.
QStringList formatLines(const QVector<OutLine>& lines);
QString padRight(const QString& s, int width);

// net 하나의 방향 주석: "출발 -> 받는곳들, ..." (예: TOP -> u_a, u_b).
QString routeComment(const NetInfo& net);
// 넷 이름별 주석 표(이름 -> routeComment).
QHash<QString, QString> buildNetComments(const QVector<NetInfo>& nets);
// 연결 넷 텍스트(NC/슬라이스/리셋 복제 reg 포함)의 주석을 찾는다.
QString commentForNet(const QString& netText,
                      const QHash<QString, QString>& comments);

}  // namespace gen
}  // namespace top
