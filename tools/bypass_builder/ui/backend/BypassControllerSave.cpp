#include "backend/BypassAppController.h"
#include <QFileInfo>
#include <QSaveFile>
#include "ErrorHint.h"
#include "api/BypassBuilder.h"

void BypassAppController::saveVerilog(const QString& pathOrUrl) {
  QString path = normalizePath(pathOrUrl);
  if (path.isEmpty()) {
    errorText_ = toolbox::formatError(toolbox::ErrorTarget::Settings,
        "바이패스 모듈 저장", "저장할 파일 경로가 비어 있습니다.",
        "저장 위치를 지정하세요.");
    pushUi();
    return;
  }
  if (!codeReady_ || last_.code.isEmpty()) {
    errorText_ = toolbox::formatError(toolbox::ErrorTarget::Settings,
        "바이패스 모듈 저장", "아직 바이패스 모듈 미리보기가 없습니다.",
        "먼저 Excel(.xlsx) 파일을 열어 미리보기를 만드세요.");
    pushUi();
    return;
  }
  if (QFileInfo(path).suffix().isEmpty()) { path += ".v"; }
  QSaveFile file(path);
  if (!file.open(QIODevice::WriteOnly)) {
    errorText_ = toolbox::formatError(toolbox::ErrorTarget::Environment,
        QFileInfo(path).fileName(),
        "파일을 열 수 없습니다: " + file.errorString(),
        "폴더 권한과 파일이 다른 프로그램에서 열려 있지 않은지 확인하세요.");
    pushUi();
    return;
  }
  const QByteArray data = last_.code.toUtf8();
  if (file.write(data) != data.size() || !file.commit()) {
    errorText_ = toolbox::formatError(toolbox::ErrorTarget::Environment,
        QFileInfo(path).fileName(),
        "바이패스 모듈 저장 실패: " + file.errorString(),
        "디스크 공간과 폴더 권한을 확인한 뒤 다시 저장하세요.");
    pushUi();
    return;
  }
  savedPath_ = path;
  errorText_.clear();
  statusText_ = "바이패스 모듈을 저장했습니다: " + path;
  pushUi();
}

void BypassAppController::saveTemplate(const QString& pathOrUrl) {
  QString path = normalizePath(pathOrUrl);
  if (path.isEmpty()) {
    errorText_ = toolbox::formatError(toolbox::ErrorTarget::Settings,
        "템플릿 다운로드", "저장할 템플릿 경로가 비어 있습니다.",
        "저장 위치를 지정하세요.");
    pushUi();
    return;
  }
  if (QFileInfo(path).suffix().isEmpty()) { path += ".xlsx"; }
  const bool filled = hasFile_ && !last_.design.ports.isEmpty();
  const bypass::Design* design = filled ? &last_.design : nullptr;
  QString err;
  if (!bypass::writeTemplate(path, design, err)) {
    errorText_ = toolbox::formatError(toolbox::ErrorTarget::Environment,
        QFileInfo(path).fileName(), err,
        "폴더 권한과 파일이 열려 있지 않은지 확인하세요.");
    pushUi();
    return;
  }
  errorText_.clear();
  statusText_ = filled
      ? "포트가 채워진 6열 Bypass 템플릿을 저장했습니다: " + path
      : "빈 6열 Bypass 템플릿을 저장했습니다: " + path;
  pushUi();
}
