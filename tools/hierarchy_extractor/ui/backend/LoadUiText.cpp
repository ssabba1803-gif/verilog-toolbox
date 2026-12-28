#include "backend/LoadUiText.h"

namespace hierui {

QString loadGrouped(int n) {
  QString s = QString::number(n);
  for (int i = s.size() - 3; i > 0; i -= 3) {
    s.insert(i, ',');
  }
  return s;
}

QString loadSeconds(double ms) {
  return QString::number(ms / 1000.0, 'f', 1) + QStringLiteral("s");
}

QString loadStageTitle(int stage) {
  switch (stage) {
    case 0: return QStringLiteral("폴더 스캔 중…");
    case 1: return QStringLiteral("Verilog 파싱 중…");
    case 2: return QStringLiteral("계층·연결 인덱스 생성 중…");
    default: return QStringLiteral("로딩 완료");
  }
}

}  // namespace hierui
