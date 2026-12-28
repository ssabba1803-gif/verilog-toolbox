#include "VpeAppController.h"
#include <QDir>
#include <QFileInfo>
#include <QUrl>
#include "../../core/exporter/SaveName.h"

void VpeAppController::setSaveDir(const QString& path) {
  QString local = path;
  if (local.startsWith("file://")) { local = QUrl(local).toLocalFile(); }
  if (local.isEmpty()) { return; }
  saveDir_ = QDir::cleanPath(local);
  settings_.setOutputDir(saveDir_);
  config_.outputDir = saveDir_.toStdString();
  appendLog("저장 폴더 변경: " + saveDir_);
  pushUi();
}

void VpeAppController::resetSaveDir() {
  saveDir_.clear();
  settings_.setOutputDir(QString());
  config_.outputDir.clear();
  appendLog("저장 폴더: 기본(입력 파일 폴더)");
  pushUi();
}

// 결과 바·저장 폴더 막대에 보여 줄 저장 폴더와 기본 파일명을 ui에 담는다.
void VpeAppController::addSaveUi(QVariantMap& m) const {
  QString dir;
  if (!saveDir_.isEmpty()) { dir = saveDir_; }
  else if (!inputPath_.isEmpty()) {
    dir = QFileInfo(inputPath_).absolutePath();
  }
  m["saveDir"] = dir;
  m["saveDirDefault"] = saveDir_.isEmpty();
  if (inputPath_.isEmpty()) {
    m["saveFileName"] = QString();
    m["savePath"] = QString();
    return;
  }
  vpe::ExtractResult view;
  if (result_.inputFile == inputPath_.toStdString()) { view = result_; }
  view.inputFile = inputPath_.toStdString();
  const QString name =
      QString::fromStdString(vpe::saveBaseName(view)) + ".xlsx";
  m["saveFileName"] = name;
  m["savePath"] = dir.isEmpty() ? name : QDir(dir).filePath(name);
}
