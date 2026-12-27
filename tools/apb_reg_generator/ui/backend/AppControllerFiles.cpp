#include "backend/ApbAppController.h"
#include <QFileInfo>
#include "ErrorHint.h"
#include "generator/TemplateWriter.h"
#include "parser/AddressMapReader.h"

void ApbAppController::openFile(const QString& pathOrUrl) {
  const QString path = normalizePath(pathOrUrl);
  doc_ = apb::MapDocument();
  lastResult_ = apb::ValidationResult();
  errors_->setErrors({});
  codeText_.clear();
  codeReady_ = false;
  validationOk_ = false;
  errorDialogOpen_ = false;
  errorText_.clear();
  fileName_.clear();
  excelPath_.clear();
  if (path.isEmpty()) {
    statusText_ = "파일 경로가 비어 있습니다.";
    errorText_ = toolbox::formatError(
        toolbox::ErrorTarget::Settings, "APB 엑셀 열기",
        "열 파일 경로가 비어 있습니다.",
        "[파일 열기]를 눌러 .xlsx 파일을 고르세요.");
    pushUi();
    return;
  }
  if (QFileInfo(path).suffix().toLower() != QLatin1String("xlsx")) {
    statusText_ = "엑셀 파일을 열지 못했습니다.";
    errorText_ = toolbox::formatError(
        toolbox::ErrorTarget::Settings, QFileInfo(path).fileName(),
        "Excel(.xlsx) 파일만 열 수 있습니다.",
        "[파일 열기]로 Address Map .xlsx를 고르거나 [템플릿 다운로드]로 "
        "양식을 받으세요.");
    pushUi();
    return;
  }
  QString err;
  if (!apb::AddressMapReader::read(path, doc_, err)) {
    statusText_ = "엑셀 파일을 열지 못했습니다.";
    errorText_ = toolbox::formatError(
        toolbox::ErrorTarget::ExcelFile, QFileInfo(path).fileName(), err,
        "파일이 있는지, Excel에서 저장한 올바른 .xlsx인지, Address Map·"
        "Signal Connection 시트가 있는지 확인하세요.");
    watcher_.clear();
    refreshPreview();
    pushUi();
    return;
  }
  fileName_ = QFileInfo(path).fileName();
  excelPath_ = path;
  recent_.add(path);
  reloadNote_.clear();
  if (autoReload_) { watcher_.watchFile(path); }
  else { watcher_.clear(); }
  statusText_ = QString("엑셀을 읽었습니다. 사용 주소 %1개. "
                        "[검증 실행]을 눌러 주세요.")
                    .arg(doc_.usedCount());
  refreshPreview();
  pushUi();
}

void ApbAppController::downloadTemplate(const QString& pathOrUrl) {
  const QString path = normalizePath(pathOrUrl);
  if (path.isEmpty()) {
    statusText_ = "템플릿을 저장하지 못했습니다.";
    errorText_ = toolbox::formatError(
        toolbox::ErrorTarget::Settings, "템플릿 저장",
        "저장할 파일 경로가 비어 있습니다.",
        "저장 위치와 파일명을 다시 지정하세요.");
    pushUi();
    return;
  }
  QString err;
  if (!apb::TemplateWriter::write(path, err)) {
    statusText_ = "템플릿을 저장하지 못했습니다.";
    errorText_ = toolbox::formatError(
        toolbox::ErrorTarget::Environment, QFileInfo(path).fileName(), err,
        "폴더에 쓸 수 있는 권한이 있는지, 파일이 Excel에서 열려 있지 "
        "않은지 확인하세요.");
    pushUi();
    return;
  }
  errorText_.clear();
  statusText_ = "템플릿을 저장했습니다: " + path;
  pushUi();
}
