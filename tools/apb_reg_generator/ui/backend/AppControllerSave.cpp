#include "backend/ApbAppController.h"
#include <QFileInfo>
#include <QSaveFile>
#include "ErrorHint.h"

void ApbAppController::saveVerilog(const QString& pathOrUrl) {
  const QString path = normalizePath(pathOrUrl);
  if (path.isEmpty()) {
    errorText_ = toolbox::formatError(
        toolbox::ErrorTarget::Settings, "Verilog 저장",
        "저장할 Verilog 파일 경로가 비어 있습니다.", "저장 위치를 지정하세요.");
    pushUi();
    return;
  }
  if (!codeReady_ || codeText_.isEmpty()) {
    errorText_ = toolbox::formatError(
        toolbox::ErrorTarget::Settings, "Verilog 저장",
        "아직 생성된 RTL이 없습니다.", "먼저 [RTL 생성]을 눌러 주세요.");
    pushUi();
    return;
  }
  QSaveFile file(path);
  if (!file.open(QIODevice::WriteOnly)) {
    errorText_ = toolbox::formatError(
        toolbox::ErrorTarget::Environment, QFileInfo(path).fileName(),
        "파일을 열 수 없습니다: " + file.errorString(),
        "폴더 권한과 파일이 다른 프로그램에서 열려 있지 않은지 확인하세요.");
    pushUi();
    return;
  }
  const QByteArray data = codeText_.toUtf8();
  if (file.write(data) != data.size() || !file.commit()) {
    errorText_ = toolbox::formatError(
        toolbox::ErrorTarget::Environment, QFileInfo(path).fileName(),
        "Verilog 파일 저장 실패: " + file.errorString(),
        "디스크 공간과 폴더 권한을 확인한 뒤 다시 저장하세요.");
    pushUi();
    return;
  }
  errorText_.clear();
  statusText_ = "Verilog 파일을 저장했습니다: " + path;
  pushUi();
}
