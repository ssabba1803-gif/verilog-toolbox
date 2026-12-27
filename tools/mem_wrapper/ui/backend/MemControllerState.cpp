#include "backend/MemAppController.h"
#include "ErrorHint.h"

namespace {

QVariantList errorsToVariant(const mem::MemResult& res) {
  QVariantList list;
  for (const mem::SourceError& e : res.errors) {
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

void countPortDirections(const QVector<mem::MemPort>& ports, int& ins,
                         int& outs) {
  ins = 0;
  outs = 0;
  for (const mem::MemPort& p : ports) {
    if (p.direction == QLatin1String("input")) { ins += 1; }
    if (p.direction == QLatin1String("output")) { outs += 1; }
  }
}

}  // namespace

void MemAppController::pushUi() {
  int ins = 0;
  int outs = 0;
  countPortDirections(last_.ports, ins, outs);
  QVariantMap map;
  map.insert("hasFile", hasFile_);
  map.insert("fileName", fileName_);
  map.insert("inputPath", inputPath_);
  map.insert("moduleName", last_.moduleName);
  map.insert("memoryType", last_.cfg.memoryType);
  map.insert("depth", last_.cfg.depth);
  map.insert("width", last_.cfg.width);
  map.insert("addrWidth", last_.cfg.addrWidth);
  map.insert("ipModule", last_.cfg.ipModule);
  map.insert("mode", last_.cfg.mode);
  map.insert("hasInit", last_.hasInit);
  map.insert("initCount", last_.initCount);
  map.insert("outputName", last_.outputName);
  map.insert("tclName", last_.tclName);
  map.insert("hexName", last_.hexName);
  map.insert("coeName", last_.coeName);
  map.insert("verilogText", last_.verilog);
  map.insert("tclText", last_.tcl);
  map.insert("hexText", last_.hexText);
  map.insert("coeText", last_.coeText);
  map.insert("codeReady", codeReady_);
  map.insert("statusText", statusText_);
  map.insert("errorText", errorText_);
  map.insert("autoReload", autoReload_);
  map.insert("reloadNote", reloadNote_);
  map.insert("recentFiles", recent_.entries());
  map.insert("suggestedUrl", suggestedUrl_);
  map.insert("templateSuggestedUrl", templateSuggestedUrl());
  map.insert("savedPath", savedPath_);
  map.insert("lastConvertPath", lastConvertPath_);
  map.insert("ports", portsToVariant());
  map.insert("portCount", last_.ports.size());
  map.insert("inputCount", ins);
  map.insert("outputCount", outs);
  map.insert("errors", errorsToVariant(last_));
  map.insert("errorCount", static_cast<int>(last_.errors.size()));
  map.insert("warningCount", 0);
  ui_ = map;
  emit uiChanged();
}
