#include "builder/TopBuilder.h"
#include "builder/TopAssemble.h"
#include "generator/TopGenerator.h"
#include "parser/FolderScan.h"
#include "parser/TopNameRule.h"
#include "parser/WorkbookReader.h"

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
  return assembleBuild(res, defs, topName, opts, edits);
}

}  // namespace top
