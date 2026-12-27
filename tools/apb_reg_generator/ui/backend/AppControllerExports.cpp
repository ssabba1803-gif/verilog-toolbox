#include "backend/ApbAppController.h"
#include <QFileInfo>
#include <QSaveFile>
#include <QUrl>
#include "ErrorHint.h"
#include "generator/CHeaderGenerator.h"

QString ApbAppController::suggestedBaseUrl(const QString& suffix) const {
  if (excelPath_.isEmpty()) { return QString(); }
  const QString base = moduleName_.isEmpty() ? QStringLiteral("apb_reg_map")
                                             : moduleName_;
  const QFileInfo info(excelPath_);
  return QUrl::fromLocalFile(info.absolutePath() + "/" + base + suffix)
      .toString();
}

bool ApbAppController::writeTextSafely(const QString& path,
                                       const QString& text,
                                       const QString& what) {
  QSaveFile file(path);
  if (!file.open(QIODevice::WriteOnly)) {
    errorText_ = toolbox::formatError(
        toolbox::ErrorTarget::Environment, QFileInfo(path).fileName(),
        what + " 파일을 열 수 없습니다: " + file.errorString(),
        "폴더 권한과 파일이 열려 있지 않은지 확인하세요.");
    pushUi();
    return false;
  }
  const QByteArray data = text.toUtf8();
  if (file.write(data) != data.size() || !file.commit()) {
    errorText_ = toolbox::formatError(
        toolbox::ErrorTarget::Environment, QFileInfo(path).fileName(),
        what + " 파일 저장 실패: " + file.errorString(),
        "디스크 공간과 폴더 권한을 확인한 뒤 다시 저장하세요.");
    pushUi();
    return false;
  }
  return true;
}

void ApbAppController::saveCHeader(const QString& pathOrUrl) {
  const QString path = normalizePath(pathOrUrl);
  if (path.isEmpty()) {
    errorText_ = toolbox::formatError(
        toolbox::ErrorTarget::Settings, "C 헤더 저장",
        "저장할 경로가 비어 있습니다.", "저장 위치를 지정하세요.");
    pushUi();
    return;
  }
  if (!codeReady_ || codeText_.isEmpty()) {
    errorText_ = toolbox::formatError(
        toolbox::ErrorTarget::Settings, "C 헤더 저장",
        "아직 생성된 RTL이 없습니다.", "먼저 [RTL 생성]을 눌러 주세요.");
    pushUi();
    return;
  }
  const QString text =
      apb::CHeaderGenerator::generate(lastResult_.design, moduleName_);
  if (!writeTextSafely(path, text, "C 헤더")) { return; }
  errorText_.clear();
  statusText_ = "C 헤더 파일을 저장했습니다: " + path;
  pushUi();
}
