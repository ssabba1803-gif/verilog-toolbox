#include <QFileInfo>
#include "ErrorHint.h"
#include "backend/TopAppController.h"
#include "backend/TopVerifyUtil.h"
#include "io/SafeSave.h"
#include "verify/Verify.h"

void TopAppController::runVerify() {
  clearVerify();
  if (!canRegenerate() || code_.isEmpty()) { return; }
  last_.code = code_;
  verifyCode_ = code_;
  verifyName_ = topName_;
  verifyResult_ = top::verify::verifyBuild(topName_, last_);
  const QString line = verifyui::summaryLine(verifyResult_);
  if (statusText_.isEmpty()) { statusText_ = line; }
  else { statusText_ += " · " + line; }
}

void TopAppController::clearVerify() {
  verifyResult_ = top::verify::VerifyResult();
  verifyCode_.clear();
  verifyName_.clear();
}

void TopAppController::setVerifyAfterBuild(bool enabled) {
  verifyAfterBuild_ = enabled;
  if (!enabled) {
    statusText_ = "생성 후 자동 L1 검증을 껐습니다. [▶ 실행]으로 다시 검증하세요.";
    pushUi();
    return;
  }
  statusText_.clear();
  runVerify();
  pushUi();
}

void TopAppController::verifyNow() {
  if (!hasFolder_) { return; }
  statusText_.clear();
  runVerify();
  pushUi();
}

void TopAppController::setVerifyFilter(const QString& filter) {
  const QStringList allowed = {"all", "fail", "manual", "skip", "pass"};
  if (!allowed.contains(filter)) { return; }
  verifyFilter_ = filter;
  pushUi();
}

void TopAppController::saveVerifyReport(const QString& pathOrUrl) {
  const QString path = normalizePath(pathOrUrl);
  if (path.isEmpty() || !verifyResult_.ran ||
      !verifyResult_.fatalError.isEmpty()) {
    errorText_ = toolbox::formatError(toolbox::ErrorTarget::Settings,
        "검증 보고서 저장", "먼저 L1 연결 검증을 실행해야 저장할 수 있습니다.",
        "[▶ 실행]으로 검증한 뒤 보고서를 저장하세요.");
    pushUi();
    return;
  }
  const bool csv =
      QFileInfo(path).suffix().toLower() == QLatin1String("csv");
  const QString text = csv
      ? top::verify::verifyReportCsv(verifyResult_)
      : top::verify::verifyReportText(verifyResult_);
  QString err;
  if (!top::saveTextFileSafely(path, text, err)) {
    errorText_ = toolbox::formatError(toolbox::ErrorTarget::Environment,
        QFileInfo(path).fileName(), err,
        "폴더 권한과 파일이 열려 있지 않은지 확인하세요.");
    pushUi();
    return;
  }
  errorText_.clear();
  statusText_ = "검증 보고서를 저장했습니다: " + path;
  pushUi();
}
