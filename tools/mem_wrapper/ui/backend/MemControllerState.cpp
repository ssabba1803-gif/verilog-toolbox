#include "backend/MemAppController.h"

void MemAppController::pushUi() {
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
  ui_ = map;
  emit uiChanged();
}
