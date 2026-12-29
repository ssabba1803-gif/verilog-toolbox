#include "builder/TopBuildFromFiles.h"
#include <QMap>
#include <algorithm>
#include "builder/InstanceExpand.h"
#include "builder/TopBuildFromFilesInternal.h"
#include "builder/TopBuilder.h"
#include "parser/WorkbookReader.h"
#include "validator/ClockResetLint.h"
#include "validator/ConcatValidator.h"
#include "validator/ModuleSignalChecks.h"
#include "validator/NetValidator.h"
#include "validator/TopLogicWarn.h"

namespace top {

BuildResult buildFromExcelFiles(const QStringList& filePaths,
                                const QString& topName) {
  BuildResult res;
  QMap<int, QString> seen;
  QVector<FoundFile> recognized;
  for (const QString& raw : filePaths) {
    FoundFile f;
    if (builderfiles::makeFoundFile(raw, f, seen, res.errors)) {
      recognized.append(f);
    }
  }
  std::sort(recognized.begin(), recognized.end(),
            [](const FoundFile& a, const FoundFile& b) {
              if (a.index != b.index) { return a.index < b.index; }
              return a.fileName < b.fileName;
            });
  res.files = recognized;
  if (!res.errors.isEmpty()) { return res; }
  QVector<ModuleSource> defs;
  for (const FoundFile& f : recognized) {
    ModuleSource mod;
    if (readModuleWorkbook(f, mod, res.errors)) { defs.append(mod); }
  }
  validateConcatRows(defs, res.errors);
  checkModuleSignals(defs, res.errors);
  res.sources = defs;
  res.modules = expandModuleInstances(defs, {}, res.errors);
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
  QString code;
  QString err;
  if (!regenerateTop(res, topName, code, err)) {
    SourceError e;
    e.file = "Top 모듈명";
    e.cause = err;
    e.action = "Top 모듈명을 영문/숫자/_/$로 쓰고 숫자로 시작하지 않게 하세요.";
    e.target = toolbox::ErrorTarget::Settings;
    res.errors.append(e);
    return res;
  }
  res.code = code;
  res.ok = true;
  return res;
}

}  // namespace top
