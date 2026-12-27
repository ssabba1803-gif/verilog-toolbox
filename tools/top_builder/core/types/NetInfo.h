#pragma once
#include <QString>
#include <QVector>

namespace top {

// 같은 Top Net Name에 연결된 서브모듈 포트 한 행의 사용 정보.
// sliced가 true면 이 행은 base[sliceHi:sliceLo] 부분 비트만 연결한다.
struct NetUse {
  int moduleIndex = 0;    // 인스턴스 고유 번호(instanceId, 없으면 su index)
  QString moduleName;
  QString instanceName;
  QString fileName;
  int excelRow = 0;
  QString subDirection;  // input | output (서브모듈 포트 방향)
  QString topType;       // input | output | wire (소문자 정규화)
  QString bitDepth;
  bool sliced = false;
  int sliceHi = 0;
  int sliceLo = 0;
};

// 동일 Top Net Name 하나에 대한 검증 결과 요약.
// sliced 네트의 bitDepth는 모든 사용처를 덮는 선언 폭(spanHi+1)의 정수다.
struct NetInfo {
  QString name;
  QString topType;   // input | output | wire
  QString bitDepth;
  bool sliced = false;
  int spanHi = 0;    // sliced일 때 Top 선언의 최상위 비트(선언은 [spanHi:0])
  QVector<NetUse> uses;
};

}  // namespace top
