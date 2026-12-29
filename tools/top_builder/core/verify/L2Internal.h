#pragma once
#include <QMap>
#include <QString>
#include <QStringList>
#include <QVector>
#include "types/BuildResult.h"
#include "verify/L2Verify.h"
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

namespace top::verify::l2detail {

QString bitTextRef(const QString& base, int bit, int width);
QString netKey(const QString& net, int bit);
QString verilogZero(int width);
QString tbModuleName(const QString& topName);
bool constBitOf(const QString& norm, int bit, QString& out);
void addDriver(Model& m, const QString& key, const QString& ref,
               const QString& initRef, int width, const QString& label);
void collectTopPorts(const BuildResult& b, Model& m);
void collectStubOutputs(const ExpectedTable& exp, Model& m);
void collectSinks(const ExpectedTable& exp, const BuildResult& b,
                  Model& m);
void addConstSink(Model& m, const QString& ref, const QString& label,
                  const QString& bit);
void addNetSink(Model& m, const QString& ref, const QString& label,
                const QString& net, int netBit);
bool concatConstBit(const ModuleSource* mod, const QString& port, int bit,
                    QString& out);

// Excel 기준표 + Top 포트 정보로 검사 모델을 채운다.
Model collectModel(const QString& topName, const BuildResult& excel);

// 모델을 자체 포함 L2 Verilog TB 텍스트로 렌더링한다.
QString renderTb(const Model& m, const QMap<QString, QString>& stubs);
QString tbDeclText(const Model& m);
QString tbTaskText(const Model& m);
QString tbStepText(const Model& m);
// 상수가 아닌 싱크(네트 구동 확인 대상)의 m.sinks 인덱스를 순서대로.
QVector<int> netSinkOrder(const Model& m);
// netIdx 순서(0=LSB) 기대 벡터. oneSinks에 든 싱크 비트만 1.
QString expectedVec(const QVector<int>& netIdx,
                    const QVector<int>& oneSinks);

// 실행 로그에서 L2_CLASS·L2_SUMMARY 값을 읽어 결과에 반영한다.
void parseRunLog(const QString& log, L2Result& res);
bool writeTextFile(const QString& path, const QString& text);
L2Result runL2FromTemp(L2Result res, const QString& topPath,
                       const QString& tbPath, const QString& simPath,
                       const QString& workDir,
                       const toolbox::SimTools& tools, int timeoutMs,
                       const std::atomic<bool>* cancel);

}  // namespace top::verify::l2detail
