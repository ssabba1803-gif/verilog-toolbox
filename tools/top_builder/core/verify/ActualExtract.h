#pragma once
#include <QHash>
#include <QString>
#include <QStringList>
#include <QVector>
#include "types/TopModel.h"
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

namespace top::verify {

// slang으로 해석할 Verilog 원문 한 개. 임시 파일 경로 대신 내용을 직접 넘긴다.
struct SlangText {
  QString name;  // 진단에 보이는 논리 이름(ASCII, 예: top_verify.v)
  QString text;  // Verilog 원문
};

// slang Verilog 파서가 이 빌드에 연결되어 있는가.
bool slangAvailable();

// top.v와 L1 블랙박스 스텁을 slang으로 다시 읽어 실제 연결을 뽑는다.
// stubOverrides(모듈명 → 스텁 원문)는 변조 테스트·외부 대조용이며, 없으면
// Excel 행으로 스텁을 만든다.
RawTop extractActual(const QString& topName, const QString& topCode,
                     const QVector<ModuleSource>& modules,
                     const QStringList& params,
                     const QHash<QString, QString>& stubOverrides);

// 내부: 메모리의 Verilog 원문들을 slang으로 해석한다(ExtractInternal.cpp).
RawTop runSlangTexts(const QVector<SlangText>& sources,
                     const QString& topName);

}  // namespace top::verify
