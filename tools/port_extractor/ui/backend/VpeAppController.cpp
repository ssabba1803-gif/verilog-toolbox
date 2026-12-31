#include "VpeAppController.h"
#include <QDir>
#include <QFileInfo>
#include "ConfigText.h"
#include "Worker.h"
#include "VpeFolderController.h"

VpeAppController::VpeAppController(QObject* parent) : QObject(parent) {
  preview_ = new PreviewModel(this);
  folder_ = new VpeFolderController(&settings_, this);
  connect(folder_, &VpeFolderController::toastRequested, this,
          [this](const QString& text, bool ok) { notifyToast(text, ok); });
  resetSteps();
  statusText_ = "RTL 폴더를 열면 하위 .v/.sv 파일을 일괄 추출합니다";
}

VpeAppController::~VpeAppController() {
  if (worker_ != nullptr) { worker_->wait(); }
}

QVariantMap VpeAppController::ui() const {
  QVariantMap m;
  m["screen"] = screen_;
  m["busy"] = busy_;
  m["statusText"] = statusText_;
  m["errorText"] = errorText_;
  m["warningText"] = warningText_;
  m["warningDetails"] = warningDetails_;
  m["canSave"] = canSave_;
  m["saved"] = result_.saved;
  m["excelPath"] = excelPath_;
  m["folderPath"] = folderPath_;
  m["moduleLabel"] = moduleLabel_;
  m["moduleNames"] = moduleNames_;
  m["progressPercent"] = progressPercent_;
  m["logText"] = logText_;
  m["copyNote"] = copyNote_;
  m["moduleChoiceOpen"] = moduleChoiceOpen_;
  m["candidates"] = candidates_;
  m["hasInput"] = !inputPath_.isEmpty();
  m["inputPath"] = inputPath_;
  m["canRefresh"] = !inputPath_.isEmpty() || screen_ == "folder";
  m["toastText"] = toastText_;
  m["toastSerial"] = toastSerial_;
  m["toastOk"] = toastOk_;
  m["topPath"] = top_.path;
  m["inputName"] = inputPath_.isEmpty()
      ? QString() : QFileInfo(inputPath_).fileName();
  m["topName"] = top_.path.isEmpty() ? QString()
                                     : QFileInfo(top_.path).fileName();
  const QVariantList insts = top_.instanceList(result_, currentModule_);
  m["topInstances"] = insts;
  m["topInstanceCount"] = insts.size();
  m["topInstanceIndex"] = top_.instanceIndex(result_, currentModule_);
  addSaveUi(m);
  const QVariantMap b = block_.ui();
  for (auto it = b.cbegin(); it != b.cend(); ++it) {
    m.insert(it.key(), it.value());
  }
  return m;
}

QObject* VpeAppController::portsModel() const { return preview_; }

QObject* VpeAppController::folder() const { return folder_; }

vpe::ExtractConfig VpeAppController::buildConfig(const QString& path) const {
  vpe::ExtractConfig cfg;
  cfg.inputFiles = {path.toStdString()};
  cfg.allowSvExtension = true;  // 단일 선택에서도 .v/.sv 모두 허용
  cfg.defines = vpe::parseDefineItems(settings_.definesText());
  cfg.parameterOverrides = vpe::parseParamItems(settings_.paramsText());
  const QString lastDir = settings_.outputDir();
  if (!lastDir.isEmpty() && QFileInfo(lastDir).isDir()) {
    cfg.outputDir = lastDir.toStdString();
  }
  if (!top_.path.isEmpty()) { cfg.topFile = top_.path.toStdString(); }
  for (auto it = top_.choice.constBegin(); it != top_.choice.constEnd();
       ++it) {
    cfg.topInstanceChoice[it.key().toStdString()] = it.value().toStdString();
  }
  return cfg;
}

void VpeAppController::pushUi() { emit uiChanged(); }

void VpeAppController::notifyToast(const QString& text, bool ok) {
  toastText_ = text;
  toastOk_ = ok;
  ++toastSerial_;
  pushUi();
}

void VpeAppController::appendLog(const QString& line) {
  logLines_ << line;
  while (logLines_.size() > 200) { logLines_.removeFirst(); }
  logText_ = logLines_.join("\n");
}
