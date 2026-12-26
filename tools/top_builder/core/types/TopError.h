#pragma once
#include <QString>

namespace top {

// 조립·검증 중 발견한 오류 하나. 파일명·행·열·원인·조치를 담는다.
struct SourceError {
  QString file;
  int row = 0;      // 1-based Excel 행. 0이면 파일 단위(또는 전체 단위) 오류.
  QString column;   // "A".."E" 또는 빈 문자열.
  QString cause;
  QString action;

  QString whereText() const;
  QString toText() const;
};

}  // namespace top
