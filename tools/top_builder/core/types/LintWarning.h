#pragma once
#include <QString>

namespace top {

// 조립을 막지 않는 참고용 경고 하나(클럭/리셋 이름 기반 점검 등).
struct LintWarning {
  QString file;
  int row = 0;
  QString signal;
  QString message;
  QString hint;

  QString whereText() const;
  QString toText() const;
};

}  // namespace top
