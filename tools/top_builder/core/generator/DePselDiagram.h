#pragma once
#include <QString>
#include <QStringList>
#include <QVector>
#include "types/TopModel.h"

namespace top {

// de / PSEL(APB) 검색으로 걸린 신호 하나: 모듈 드라이버 → 로드(들) 연결.
struct DePselSignal {
  QString name;        // Top Net 전체 이름 (netBase)
  QString width;       // Bit Depth 원문
  QString topType;     // input | output | wire | reg
  bool de = false;
  bool apb = false;
  QStringList drivers;  // instanceName (서브모듈 output)
  QStringList loads;    // instanceName (서브모듈 input)
  int fanout = 1;
  bool multi = false;
  bool unconnected = false;
};

struct DePselModule {
  QString instance;
  QString moduleName;
  int deCount = 0;
  int apbCount = 0;
  bool connected = false;
};

struct DePselDiagram {
  QVector<DePselSignal> links;
  QVector<DePselModule> modules;
  QStringList unconnected;   // NC·상수 등 매칭됐지만 연결이 없는 포트
  int deSignals = 0;
  int apbSignals = 0;
  int multiCount = 0;
  int unconnCount = 0;
  bool empty() const { return links.isEmpty() && unconnected.isEmpty(); }
};

// BuildResult.modules(펼친 인스턴스 행)에서 de / psel 이름을 가진
// 연결 신호만 골라 그래프를 만든다.
DePselDiagram buildDePselDiagram(const QVector<ModuleSource>& modules);

// 흰 배경 연결도 SVG. highlightInstance는 강조(선택)할 인스턴스 이름.
// 매칭 신호가 없으면 빈 문자열을 돌려준다.
QString buildDePselSvg(const QString& topName, const DePselDiagram& dg,
                       const QString& highlightInstance = QString());

}  // namespace top
