#pragma once
#include <QString>
#include <QVector>

namespace top {

// Top Type이 wire 또는 reg이면 내부 wire로 표현한다.
inline bool isWireNetType(const QString& t) {
  return t == QStringLiteral("wire") || t == QStringLiteral("reg");
}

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
  bool logic = false;  // 점검 열(Top 로직 연결) 행
  // 조건 매크로(USE_FPGA 등)에 따른 사용 상태: 0=항상, 1=OFF에서만, 2=ON에서만.
  int condState = 0;
  QString condMacro;
};

// 동일 Top Net Name 하나에 대한 검증 결과 요약.
// sliced 네트의 bitDepth는 모든 사용처를 덮는 선언 폭(spanHi+1)의 정수다.
struct NetInfo {
  QString name;
  QString topType;   // input | output | wire
  QString bitDepth;
  bool sliced = false;
  int spanHi = 0;    // sliced일 때 Top 선언의 최상위 비트(선언은 [spanHi:0])
  bool hasLogic = false;  // 이 네트에 Top 로직 연결(점검) 행이 있다
  // 네트 자체의 조건 상태(모든 사용처가 같은 조건일 때만 0이 아님).
  int condState = 0;  // 0=항상, 1=macro OFF에서만(ifndef), 2=ON에서만(ifdef)
  QString condMacro;
  QVector<NetUse> uses;
};

}  // namespace top
