#include "VpeAppController.h"
#include <QDir>
#include <QFileInfo>
#include "VpeFolderController.h"
#include "../../core/exporter/SaveName.h"

// 결과 바·저장 경로 막대에 보여 줄 저장 폴더와 기본 파일명을 ui에 담는다.
// 저장 폴더는 마지막으로 Excel을 저장한 폴더(SettingsStore outputDir)를
// 그대로 쓰고, 저장 기록이 없으면 입력 파일 폴더를 보여 준다.
void VpeAppController::addSaveUi(QVariantMap& m) const {
  QString dir = settings_.outputDir();
  if (dir.isEmpty() || !QFileInfo(dir).isDir()) {
    dir = inputPath_.isEmpty() ? dir : QFileInfo(inputPath_).absolutePath();
  }
  m["saveDir"] = dir;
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
