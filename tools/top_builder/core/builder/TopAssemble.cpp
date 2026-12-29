#include "builder/TopAssemble.h"
#include "builder/InstanceExpand.h"
#include "builder/RowEditApply.h"
#include "builder/TopBuilder.h"
#include "validator/ClockResetLint.h"
#include "validator/ConcatValidator.h"
#include "validator/FpgaWarn.h"
#include "validator/ModuleSignalChecks.h"
#include "validator/NetValidator.h"
#include "validator/TopLogicWarn.h"

namespace top {

BuildResult assembleBuild(BuildResult res,
                          const QVector<ModuleSource>& defs,
                          const QString& topName,
                          const QMap<QString, InstanceOptions>& opts,
                          const RowEditMap& edits) {
  QVector<ModuleSource> sources = defs;
  applyRowEdits(sources, edits, res.errors);
  validateConcatRows(sources, res.errors);
  checkModuleSignals(sources, res.errors);
  res.sources = sources;
  res.modules = expandModuleInstances(sources, opts, res.errors);
  res.instanceCount = static_cast<int>(res.modules.size());
  const NetCheckOutput chk = validateNets(res.modules, res.errors);
  res.nets = chk.nets;
  res.params = chk.params;
  for (const NetInfo& n : res.nets) {
    if (isWireNetType(n.topType)) { res.wireCount += 1; }
    if (n.topType == "input" || n.topType == "output") {
      res.portCount += 1;
    }
  }
  if (!res.errors.isEmpty()) { return res; }
  res.warnings = checkClockResetLint(res.modules);
  res.warnings += checkTopLogicNotes(res.modules);
  res.warnings += checkFpgaWarnings(res.modules, res.nets);
  QString code;
  QString err;
  if (!regenerateTop(res, topName, code, err)) {
    SourceError e;
    e.file = QStringLiteral("Top 모듈명");
    e.cause = err;
    e.action = "Top 모듈명을 영문/숫자/_/$로 쓰고 숫자로 시작하지 않게, "
        "키워드·포트·인스턴스·서브모듈 이름과 다르게 정하세요.";
    e.target = toolbox::ErrorTarget::Settings;
    res.errors.append(e);
    return res;
  }
  res.code = code;
  res.ok = true;
  return res;
}

}  // namespace top
