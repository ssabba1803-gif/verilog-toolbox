#include "backend/TopAppController.h"
#include <QFileInfo>
#include "ErrorHint.h"
#include "builder/TopBuilder.h"
#include "parser/TopNameRule.h"

void TopAppController::applyBuild(const top::BuildResult& res,
                                  bool autoVerify) {
  last_ = res;
  code_ = res.code;
  int recognized = 0;
  for (const top::FoundFile& f : res.files) {
    if (f.recognized) { recognized += 1; }
  }
  if (res.files.isEmpty()) {
    errorText_ = toolbox::formatError(
        toolbox::ErrorTarget::ExcelFile, QFileInfo(folderPath_).fileName(),
        "폴더에 .xlsx 파일이 없습니다.",
        "su<숫자>_<모듈명>.xlsx 파일이 있는 폴더를 고르세요.");
    statusText_ = "su<숫자>_<모듈명>.xlsx 파일이 있는 폴더를 고르세요.";
    errorDialogOpen_ = false;
    clearVerify();
    pushUi();
    return;
  }
  if (recognized == 0) {
    errorText_ = toolbox::formatError(
        toolbox::ErrorTarget::ExcelFile, QFileInfo(folderPath_).fileName(),
        "su<숫자>_<모듈명>.xlsx 형식으로 인식된 파일이 없습니다.",
        "파일명을 su1_모듈명.xlsx 형식으로 바꾼 뒤 [▶ 실행]을 누르세요.");
    statusText_ = "파일명을 su1_모듈명.xlsx 형식으로 바꾼 뒤 [▶ 실행]을 "
        "누르세요.";
    errorDialogOpen_ = false;
    clearVerify();
    pushUi();
    return;
  }
  errorText_.clear();
  errorDialogOpen_ = false;
  if (res.ok) {
    statusText_ = QString("조립 완료: 모듈 %1개 · 인스턴스 %2개 · 포트 %3개 · "
                          "wire %4개 · 파라미터 %5개")
                      .arg(recognized).arg(res.instanceCount)
                      .arg(res.portCount).arg(res.wireCount)
                      .arg(res.params.size());
  } else {
    statusText_ = QString("오류 %1건 — Top Verilog 생성이 차단됩니다.")
                      .arg(res.errors.size());
  }
  if (res.ok && !res.warnings.isEmpty()) {
    statusText_ += QString(" · 경고 %1건").arg(res.warnings.size());
  }
  if (res.ok && autoVerify && verifyAfterBuild_) { runVerify(); }
  else { clearVerify(); }
  pushUi();
}

void TopAppController::setTopName(const QString& name) {
  topName_ = name.trimmed();
  topNameError_ = top::topModuleNameError(topName_);
  if (!canRegenerate()) {
    pushUi();
    return;
  }
  QString code, err;
  if (!top::regenerateTop(last_, topName_, code, err)) {
    topNameError_ = err;
    code_.clear();
    pushUi();
    return;
  }
  code_ = code;
  last_.code = code;
  last_.ok = true;
  statusText_ = "Top 모듈명을 바꿔 .v 미리보기를 다시 만들었습니다: " +
      topName_;
  if (verifyAfterBuild_) { runVerify(); }
  else { clearVerify(); }
  pushUi();
}
