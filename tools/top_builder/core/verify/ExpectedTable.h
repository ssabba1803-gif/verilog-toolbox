#pragma once
#include <QHash>
#include <QMap>
#include <QString>
#include <QStringList>
#include <QVector>
#include "types/BuildResult.h"
namespace top::verify {

// 기대 연결표의 포트 하나(비트 인덱스 0 = LSB).
struct ExpPort {
  QString instance;
  QString moduleName;
  QString port;
  QString dir;
  QString kind;  // net | slice | concat | const | nc | top_logic
  QString file;
  QString rawWidth;  // Excel Bit Depth 원문
  int excelRow = 0;
  int width = 0;
  bool widthKnown = true;
  bool openNc = false;
  QVector<QString> netName;   // 비트별 Top 네트 이름(상수·NC면 빈 값)
  QVector<int> netBit;        // 비트별 Top 네트 비트 번호
  QStringList bitConst;       // 비트별 정규화 상수 값(네트·NC면 빈 값)
  QStringList bitRaw;         // 비트별 상수 원문(예: 4'hF)
};

struct ExpectedTable {
  QStringList instanceOrder;
  QMap<QString, QString> instanceModule;
  QVector<ExpPort> ports;
  QHash<QString, bool> hasPort;  // "instance#port"
};

// Bit Depth가 정수(1 이상)면 out에 넣고 true.
bool parseWidthInt(const QString& bitDepth, int& out);

// Excel 행(펼쳐진 인스턴스 포함)에서 기대 연결표를 만든다.
ExpectedTable buildExpected(const BuildResult& build);

}  // namespace top::verify

namespace top::verify {

// 행 하나의 기대 비트 배열(네트/슬라이스/연접/상수)을 채운다.
// 폭을 읽을 수 없으면 false.
bool fillExpectedBits(ExpPort& port, const ModuleSource& module,
                      const InputRow& row);

}  // namespace top::verify
