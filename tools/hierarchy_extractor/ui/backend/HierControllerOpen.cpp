#include "backend/HierAppController.h"
#include <QDir>

// 폴더 열기 하나만 UI에 둔다. 입력 경로는 폴더(또는 끌어다 놓은 .f/.v 파일)다.
void HierAppController::openFolder(const QString& pathOrUrl) {
  const QString path = normalizePath(pathOrUrl);
  cfg_ = hv::ScanConfig{};
  applyOptionsToConfig(excludeText_);
  cfg_.inputs = {path.toStdString()};
  inputPath_ = path;
  inputLabel_ = QDir(path).dirName();
  hasInput_ = true;
  hasSyntax_ = false;
  extract();
}
