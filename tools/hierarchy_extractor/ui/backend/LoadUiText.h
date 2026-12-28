#pragma once
#include <QString>

namespace hierui {

QString loadGrouped(int n);              // 1240 -> "1,240"
QString loadSeconds(double ms);          // 1200 -> "1.2s"
QString loadStageTitle(int stage);       // 0..3 단계 문구

}  // namespace hierui
