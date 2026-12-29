#pragma once
#include <QMap>
#include <QString>
#include <QStringList>
#include <QVector>
#include "types/BuildResult.h"
#include "verify/L2Model.h"
#include "verify/L2Verify.h"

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
QString tbTaskText();
QString tbStepText(const Model& m);

// 실행 로그에서 L2_CLASS·L2_SUMMARY 값을 읽어 결과에 반영한다.
void parseRunLog(const QString& log, L2Result& res);
bool writeTextFile(const QString& path, const QString& text);
L2Result runL2FromTemp(L2Result res, const QString& topPath,
                       const QString& tbPath, const QString& simPath,
                       const QString& workDir,
                       const toolbox::SimTools& tools, int timeoutMs);

}  // namespace top::verify::l2detail
