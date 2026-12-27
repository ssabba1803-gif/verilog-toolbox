#include "backend/ApbAppController.h"
#include <QFileInfo>
#include "ErrorHint.h"
#include "generator/SpecDocGenerator.h"

void ApbAppController::saveSpecDoc(const QString& pathOrUrl) {
  const QString path = normalizePath(pathOrUrl);
  if (path.isEmpty()) {
    errorText_ = toolbox::formatError(
        toolbox::ErrorTarget::Settings, "사양서 저장",
        "저장할 경로가 비어 있습니다.", "저장 위치를 지정하세요.");
    pushUi();
    return;
  }
  if (!codeReady_ || codeText_.isEmpty()) {
    errorText_ = toolbox::formatError(
        toolbox::ErrorTarget::Settings, "사양서 저장",
        "아직 생성된 RTL이 없습니다.", "먼저 [RTL 생성]을 눌러 주세요.");
    pushUi();
    return;
  }
  const bool markdown =
      QFileInfo(path).suffix().compare(QLatin1String("md"),
                                       Qt::CaseInsensitive) == 0;
  const QString text = markdown
      ? apb::SpecDocGenerator::generateMarkdown(lastResult_.design,
                                                moduleName_)
      : apb::SpecDocGenerator::generateHtml(lastResult_.design, moduleName_);
  if (!writeTextSafely(path, text,
                       markdown ? "사양서(.md)" : "사양서(.html)")) {
    return;
  }
  errorText_.clear();
  statusText_ = "레지스터 사양서를 저장했습니다: " + path;
  pushUi();
}
