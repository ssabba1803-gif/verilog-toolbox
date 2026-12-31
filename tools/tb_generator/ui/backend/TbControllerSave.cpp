#include "backend/TbAppController.h"
#include <QFileInfo>
#include <QSaveFile>
#include "ErrorHint.h"

void TbAppController::saveTestbench(const QString& pathOrUrl) {
  QString path = normalizePath(pathOrUrl);
  if (path.isEmpty()) {
    errorText_ = toolbox::formatError(
        toolbox::ErrorTarget::Settings, "테스트벤치 저장",
        "저장할 파일 경로가 비어 있습니다.", "저장 위치를 지정하세요.");
    notifyToast(QStringLiteral("저장 실패 · 저장할 파일 경로가 비어 있습니다"),
                false);
    return;
  }
  if (!codeReady_ || code_.isEmpty()) {
    errorText_ = toolbox::formatError(
        toolbox::ErrorTarget::Settings, "테스트벤치 저장",
        "아직 테스트벤치 미리보기가 없습니다.",
        "먼저 .v 또는 .xlsx 파일을 열어 미리보기를 만드세요.");
    notifyToast(QStringLiteral("저장 실패 · 먼저 테스트벤치 미리보기를 만드세요"),
                false);
    return;
  }
  if (QFileInfo(path).suffix().isEmpty()) { path += ".v"; }
  QSaveFile file(path);
  if (!file.open(QIODevice::WriteOnly)) {
    errorText_ = toolbox::formatError(
        toolbox::ErrorTarget::Environment, QFileInfo(path).fileName(),
        "파일을 열 수 없습니다: " + file.errorString(),
        "폴더 권한과 파일이 다른 프로그램에서 열려 있지 않은지 확인하세요.");
    notifyToast(QStringLiteral("저장 실패 · %1").arg(QFileInfo(path).fileName()),
                false);
    return;
  }
  const QByteArray data = code_.toUtf8();
  if (file.write(data) != data.size() || !file.commit()) {
    errorText_ = toolbox::formatError(
        toolbox::ErrorTarget::Environment, QFileInfo(path).fileName(),
        "테스트벤치 저장 실패: " + file.errorString(),
        "디스크 공간과 폴더 권한을 확인한 뒤 다시 저장하세요.");
    notifyToast(QStringLiteral("저장 실패 · %1").arg(QFileInfo(path).fileName()),
                false);
    return;
  }
  savedPath_ = path;
  errorText_.clear();
  statusText_ = "테스트벤치를 저장했습니다: " + path;
  notifyToast(QStringLiteral("저장 완료 · %1  ·  %2")
                  .arg(QFileInfo(path).fileName(),
                       QFileInfo(path).absolutePath()));
}
