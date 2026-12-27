#include "backend/BypassAppController.h"
#include "ErrorHint.h"

namespace {

QVariantList errorsToVariant(const bypass::BypassResult& res) {
  QVariantList list;
  for (const bypass::SourceError& e : res.errors) {
    QString where = e.file;
    if (e.row > 0) { where += QString(" %1행").arg(e.row); }
    if (e.row > 0 && !e.column.isEmpty()) {
      where += QString(" %1열").arg(e.column);
    }
    QVariantMap m;
    m.insert("where", where);
    m.insert("cause", e.cause);
    m.insert("action", e.action);
    m.insert("hint", toolbox::errorBadge(e.target));
    list.append(m);
  }
  return list;
}

}  // namespace

void BypassAppController::pushUi() {
  QVariantMap map;
  map.insert("hasFile", hasFile_);
  map.insert("fileName", fileName_);
  map.insert("inputPath", inputPath_);
  map.insert("moduleName", last_.design.moduleName);
  map.insert("outputName", last_.outputName);
  map.insert("fromExcel", last_.design.fromExcel);
  map.insert("statusText", statusText_);
  map.insert("errorText", errorText_);
  map.insert("codeText", last_.code);
  map.insert("codeReady", codeReady_);
  map.insert("autoReload", autoReload_);
  map.insert("reloadNote", reloadNote_);
  map.insert("recentFiles", recent_.entries());
  map.insert("suggestedUrl", suggestedUrl_);
  map.insert("templateSuggestedUrl", templateSuggestedUrl());
  map.insert("savedPath", savedPath_);
  map.insert("errors", errorsToVariant(last_));
  map.insert("errorCount", static_cast<int>(last_.errors.size()));
  map.insert("warningCount", 0);
  map.insert("inputCount", last_.inputCount);
  map.insert("outputCount", last_.outputCount);
  map.insert("totalPortCount", last_.inputCount + last_.outputCount);
  map.insert("directCount", last_.directCount);
  map.insert("preadyCount", last_.preadyCount);
  map.insert("zeroCount", last_.zeroCount);
  map.insert("constCount", last_.constCount);
  map.insert("bypassCount",
             last_.directCount + last_.preadyCount + last_.constCount);
  ui_ = map;
  emit uiChanged();
}
