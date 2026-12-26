#pragma once
#include <QString>
#include <QVector>

namespace top {

// 같은 Top Net Name에 연결된 서브모듈 포트 한 행의 사용 정보.
struct NetUse {
  int moduleIndex = 0;
  QString moduleName;
  QString fileName;
  int excelRow = 0;
  QString subDirection;  // input | output (서브모듈 포트 방향)
  QString topType;       // input | output | wire (소문자 정규화)
  QString bitDepth;
};

// 동일 Top Net Name 하나에 대한 검증 결과 요약.
struct NetInfo {
  QString name;
  QString topType;   // input | output | wire
  QString bitDepth;
  QVector<NetUse> uses;
};

}  // namespace top
