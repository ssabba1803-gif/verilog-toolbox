#pragma once
#include <QMap>
#include <QString>
#include <QStringList>
#include <QVector>
#include "types/BuildResult.h"
#include "verify/ExpectedTable.h"

namespace top::verify::l2detail {

struct TopPort {
  QString name;
  QString dir;
  int width = 1;
};

// 연결 한 비트의 구동원: Top 입력 포트 비트 또는 서브모듈 출력 reg 비트.
struct Driver {
  QString key;      // "net#bit"
  QString ref;      // "dut.u_src.bb[0]" 또는 "din[0]"
  QString initRef;  // "dut.u_src.bb" 또는 "din"
  int width = 1;
  QString label;
};

// 확인 대상 입력 비트: 상수 확인 또는 네트 구동 확인.
struct Sink {
  bool isConst = false;
  QString ref;       // "dut.u_leaf.aa[8]" 또는 Top 출력 "dout[0]"
  QString label;
  QString net;
  int netBit = 0;
  QString constBit;  // "1" / "0"
  bool hasDriver = false;
  QString driverKey;
};

// TB로 렌더링할 연결 검사 모델.
struct Model {
  QString topName;
  QString tbModule;
  QVector<TopPort> topPorts;
  QVector<Driver> drivers;
  QMap<QString, int> driverIndex;
  QVector<Sink> sinks;  // NC는 제외하고 skippedBits로 센다
  QMap<QString, QVector<int>> groups;  // 구동원 key → Sink 인덱스
  QStringList groupOrder;
  int skippedBits = 0;
  bool unresolved = false;
  QStringList unresolvedNotes;
};

}  // namespace top::verify::l2detail
