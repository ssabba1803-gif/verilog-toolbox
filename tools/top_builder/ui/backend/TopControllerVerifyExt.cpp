#include <QFile>
#include <QFileInfo>
#include "ErrorHint.h"
#include "backend/TopAppController.h"
#include "backend/TopVerifyUtil.h"
#include "io/SafeSave.h"
#include "verify/L2Verify.h"
#include "verify/Verify.h"

void TopAppController::verifyExternalFile(const QString& pathOrUrl) {
  const QString path = normalizePath(pathOrUrl);
  errorText_.clear();
  QFile in(path);
  const bool readOk = !path.isEmpty() && in.open(QIODevice::ReadOnly);
  if (!readOk) {
    errorText_ = toolbox::formatError(toolbox::ErrorTarget::Environment,
        QFileInfo(path).fileName(), "외부 top.v 파일을 읽을 수 없습니다.",
        "파일 경로와 읽기 권한을 확인하세요.");
    pushUi();
    return;
  }
  const QString text = QString::fromUtf8(in.readAll());
  in.close();
  if (!canRegenerate() || text.trimmed().isEmpty()) {
    errorText_ = toolbox::formatError(toolbox::ErrorTarget::Settings,
        "외부 top.v 검증", "먼저 Excel 폴더를 열어 기준표를 준비하세요.",
        "su<숫자>_<모듈명>.xlsx 폴더를 연 뒤 다시 시도하세요.");
    pushUi();
    return;
  }
  QString name = top::verify::detectTopModuleName(text);
  if (name.isEmpty()) { name = topName_; }
  verifyResult_ = top::verify::verifyTopCode(
      name, last_.modules, last_.nets, last_.params, text);
  verifyCode_ = text;
  verifyName_ = name;
  statusText_ = "외부 top.v(" + QFileInfo(path).fileName() + ") " +
      verifyui::summaryLine(verifyResult_);
  pushUi();
}

void TopAppController::emitL2Tb(const QString& pathOrUrl) {
  const QString path = normalizePath(pathOrUrl);
  const QString code = verifyCode_.isEmpty() ? code_ : verifyCode_;
  const QString name = verifyName_.isEmpty() ? topName_ : verifyName_;
  const bool ready = !path.isEmpty() && !code.isEmpty() && canRegenerate();
  if (!ready) {
    errorText_ = toolbox::formatError(toolbox::ErrorTarget::Settings,
        "L2 TB 생성", "먼저 폴더를 열어 Top 코드나 검증 대상 top.v를 준비하세요.",
        "[검증만 다시] 또는 [외부 top.v 검증] 뒤 다시 시도하세요.");
    pushUi();
    return;
  }
  const top::verify::L2Result l2 =
      top::verify::generateL2Tb(name, last_, code);
  if (!l2.emitted) {
    errorText_ = toolbox::formatError(toolbox::ErrorTarget::Settings,
        "L2 TB 생성", l2.errorText, "Excel 연결 내용을 확인하세요.");
    pushUi();
    return;
  }
  QString err;
  if (!top::saveTextFileSafely(path, l2.tbText, err)) {
    errorText_ = toolbox::formatError(toolbox::ErrorTarget::Environment,
        QFileInfo(path).fileName(), err,
        "폴더 권한과 파일이 열려 있지 않은지 확인하세요.");
    pushUi();
    return;
  }
  errorText_.clear();
  statusText_ = QString("L2 연결 TB를 저장했습니다: %1 (%2 groups)")
      .arg(path).arg(l2.driverGroups);
  pushUi();
}
