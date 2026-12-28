#include "builder/TopBuilder.h"
#include "builder/InstanceExpand.h"
#include "builder/RowEditApply.h"
#include "generator/TopGenerator.h"
#include "parser/FolderScan.h"
#include "parser/TopNameRule.h"
#include "parser/WorkbookReader.h"
#include "validator/ClockResetLint.h"
#include "validator/ConcatValidator.h"
#include "validator/ModuleSignalChecks.h"
#include "validator/TopLogicWarn.h"
#include "validator/NetValidator.h"

namespace top {

bool regenerateTop(const BuildResult& parsed, const QString& topName,
                   QString& code, QString& error) {
  code.clear();
  error.clear();
  const QString nameErr = topModuleNameError(topName.trimmed());
  if (!nameErr.isEmpty()) { error = nameErr; return false; }
  if (parsed.modules.isEmpty()) {
    error = "조립할 su<숫자>_<모듈명>.xlsx 모듈이 없습니다.";
    return false;
  }
  const QString clash = topNameClashError(topName, parsed.modules,
                                          parsed.nets);
  if (!clash.isEmpty()) { error = clash; return false; }
  return generateTop(topName.trimmed(), parsed.modules, parsed.nets,
                     parsed.params, code, error);
}

BuildResult buildFromFolder(const QString& folderPath, const QString& topName,
                            const QMap<QString, InstanceOptions>& opts,
                            const RowEditMap& edits) {
  BuildResult res;
  res.folderPath = folderPath;
  const ScanResult scan = scanFolder(folderPath);
  res.files = scan.files;
  res.errors = scan.errors;
  QVector<ModuleSource> defs;
  for (const FoundFile& f : scan.files) {
    if (!f.recognized) { continue; }
    ModuleSource mod;
    const bool ok = readModuleWorkbook(f, mod, res.errors);
    if (ok) { defs.append(mod); }
  }
  applyRowEdits(defs, edits, res.errors);
  validateConcatRows(defs, res.errors);
  checkModuleSignals(defs, res.errors);
  res.sources = defs;
  res.modules = expandModuleInstances(defs, opts, res.errors);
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
  QString code, err;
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
