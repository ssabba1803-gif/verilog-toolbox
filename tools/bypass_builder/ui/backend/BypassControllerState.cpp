#include "backend/BypassAppController.h"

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
  map.insert("rules", rulesToVariant());
  map.insert("inputCount", last_.inputCount);
  map.insert("outputCount", last_.outputCount);
  map.insert("directCount", last_.directCount);
  map.insert("preadyCount", last_.preadyCount);
  map.insert("zeroCount", last_.zeroCount);
  map.insert("constCount", last_.constCount);
  ui_ = map;
  emit uiChanged();
}
