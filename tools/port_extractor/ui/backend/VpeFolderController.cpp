#include "backend/VpeFolderController.h"
#include <QUrl>
#include "ConfigText.h"
#include "SettingsStore.h"
#include "backend/BatchWorker.h"

VpeFolderController::VpeFolderController(SettingsStore* settings,
                                         QObject* parent)
    : QObject(parent), settings_(settings) {
  pushUi();
}

VpeFolderController::~VpeFolderController() {
  if (worker_ != nullptr) { worker_->wait(); }
}

vpe::ExtractConfig VpeFolderController::baseConfig() const {
  vpe::ExtractConfig cfg;
  for (const QString& d : headerDirs_) {
    cfg.extraIncludeDirs.push_back(d.toStdString());
  }
  if (settings_ == nullptr) { return cfg; }
  cfg.defines = vpe::parseDefineItems(settings_->definesText());
  cfg.parameterOverrides = vpe::parseParamItems(settings_->paramsText());
  return cfg;
}

void VpeFolderController::clearState() {
  items_.clear();
  folder_.clear();
  folderName_.clear();
  outputDir_.clear();
  errorText_.clear();
  progressText_.clear();
  summaryText_.clear();
  failedText_.clear();
  warningText_.clear();
  headerDirs_.clear();
  topPlan_ = vpe::FolderTopPlan{};
  topChoice_.clear();
  topAuto_.clear();
  done_ = false;
  successCount_ = 0;
  failedCount_ = 0;
  batchTotal_ = 0;
  pv_.reset();
}

void VpeFolderController::reset() {
  if (busy_) { return; }
  clearState();
  pushUi();
}

void VpeFolderController::setItemChecked(int index, bool checked) {
  if (busy_ || index < 0 || index >= items_.size()) { return; }
  if (!items_[index].recognized || items_[index].topRole == "top") {
    return;
  }
  items_[index].checked = checked;
  pushUi();
}

void VpeFolderController::selectAll(bool checked) {
  if (busy_) { return; }
  for (Item& it : items_) {
    if (it.recognized && it.topRole != "top") { it.checked = checked; }
  }
  pushUi();
}

void VpeFolderController::setOutputDir(const QString& pathOrUrl) {
  QString path = pathOrUrl;
  if (path.startsWith("file://")) { path = QUrl(path).toLocalFile(); }
  if (path.isEmpty()) { return; }
  outputDir_ = path;
  pushUi();
}
