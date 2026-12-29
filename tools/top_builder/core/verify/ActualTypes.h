#pragma once
#include <QHash>
#include <QString>
#include <QStringList>
#include <QVector>

namespace top::verify {

// top.v 연결 한 비트: Top 네트 한 비트 또는 상수(또는 없음).
struct ConnBit {
  enum Kind { None, Net, Const };
  Kind kind = None;
  QString net;       // 수집 중에는 기호 경로, 마지막에 상대 이름
  int bit = -1;      // 기호 범위의 절대 비트 번호(예: [7:0]의 7)
  QString constNorm; // 상수 비교용 정규화 이진 문자열
};

struct ActualPort {
  QString name;
  QString dir;  // input | output | inout
  int width = 0;
  bool exprMismatch = false;  // 연결 식 폭 ≠ 포트 폭(암시 변환)
  int line = 0;               // top.v 연결 줄 번호
  QVector<ConnBit> bits;      // LSB 인덱스 0..width-1
};

struct ActualInstance {
  QString name;
  QString moduleName;
  int line = 0;
  QVector<ActualPort> ports;
};

struct TopPortDecl {
  QString name;
  QString dir;
  int width = 0;
};

// 연속 assign을 따라가기 위한 비트 연결 지도.
struct AssignMaps {
  QHash<QString, ConnBit> driverOf;  // 좌변 비트 → 구동 식 우변 비트
  QHash<QString, ConnBit> sinkOf;    // 우변 비트 → 좌변 비트
};

struct RawTop {
  QVector<ActualInstance> instances;
  QVector<TopPortDecl> topPorts;
  AssignMaps maps;
  QString rootPath;
  bool ok = false;
  QString fatalError;
  QStringList diagnostics;
};

}  // namespace top::verify
