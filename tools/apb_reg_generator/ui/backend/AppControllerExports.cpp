#include "backend/ApbAppController.h"
#include <QFileInfo>
#include <QSaveFile>
#include <QUrl>
#include "generator/CHeaderGenerator.h"
#include "generator/SpecDocGenerator.h"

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
    errorText_ = what + " 파일을 열 수 없습니다: " + file.errorString();
    pushUi();
    return false;
  }
  const QByteArray data = text.toUtf8();
  if (file.write(data) != data.size() || !file.commit()) {
    errorText_ = what + " 파일 저장 실패: " + file.errorString();
    pushUi();
    return false;
  }
  return true;
}

void ApbAppController::saveCHeader(const QString& pathOrUrl) {
  const QString path = normalizePath(pathOrUrl);
  if (path.isEmpty()) {
    errorText_ = "저장할 C 헤더 파일 경로가 비어 있습니다.";
    pushUi();
    return;
  }
  if (!codeReady_ || codeText_.isEmpty()) {
    errorText_ = "먼저 [RTL 생성]을 실행하세요.";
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

void ApbAppController::saveSpecDoc(const QString& pathOrUrl) {
  const QString path = normalizePath(pathOrUrl);
  if (path.isEmpty()) {
    errorText_ = "저장할 사양서 파일 경로가 비어 있습니다.";
    pushUi();
    return;
  }
  if (!codeReady_ || codeText_.isEmpty()) {
    errorText_ = "먼저 [RTL 생성]을 실행하세요.";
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
  if (!writeTextSafely(path, text, markdown ? "사양서(.md)" : "사양서(.html)")) {
    return;
  }
  errorText_.clear();
  statusText_ = "레지스터 사양서를 저장했습니다: " + path;
  pushUi();
}
