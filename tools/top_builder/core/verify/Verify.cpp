#include "verify/Verify.h"
#include <QElapsedTimer>
#include <QSet>
#include "verify/ActualExtract.h"
#include "verify/VerifyCompare.h"

namespace top::verify {

VerifyResult verifyTopCode(
    const QString& topName, const QVector<ModuleSource>& modules,
    const QVector<NetInfo>& nets, const QStringList& params,
    const QString& topCode,
    const QHash<QString, QString>& stubOverrides) {
  QElapsedTimer timer;
  timer.start();
  VerifyResult res;
  res.ran = true;
  res.topName = topName;
  if (!slangAvailable()) {
    res.fatalError =
        "Verilog 문법 분석 엔진(slang)이 포함되지 않은 빌드입니다.";
    res.elapsedMs = static_cast<int>(timer.elapsed());
    return res;
  }
  BuildResult view;
  view.modules = modules;
  const ExpectedTable exp = buildExpected(view);
  QSet<QString> logicNets;
  for (const NetInfo& n : nets) {
    if (n.hasLogic) { logicNets.insert(n.name); }
  }
  const RawTop raw =
      extractActual(topName, topCode, modules, params, stubOverrides);
  if (!raw.ok) {
    res.fatalError = raw.fatalError;
    res.diagnostics = raw.diagnostics;
    res.elapsedMs = static_cast<int>(timer.elapsed());
    return res;
  }
  res.instanceCount = static_cast<int>(raw.instances.size());
  compareTop(exp, raw, res);
  analyzeNetGraph(raw, logicNets, res);
  res.ok = res.failCount == 0;
  res.elapsedMs = static_cast<int>(timer.elapsed());
  return res;
}

VerifyResult verifyBuild(const QString& topName, const BuildResult& build) {
  return verifyTopCode(topName, build.modules, build.nets, build.params,
                       build.code, {});
}

}  // namespace top::verify
