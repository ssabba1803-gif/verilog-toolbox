#include "backend/BypassAppController.h"
#include <QFileInfo>
#include <QTime>
#include "ErrorHint.h"
#include "api/BypassBuilder.h"

void BypassAppController::loadFile(const QString& path) {
  inputPath_ = path;
  fileName_ = QFileInfo(path).fileName();
  hasFile_ = true;
  recent_.add(path);
  reloadNote_.clear();
  savedPath_.clear();
  if (autoReload_) { watcher_.watchFile(path); }
  else { watcher_.clear(); }
  bypass::BypassResult res;
  const bool ok = bypass::buildFromExcel(path, res);
  if (!ok && res.design.moduleName.isEmpty()) {
    hasFile_ = false;
    last_ = bypass::BypassResult();
    codeReady_ = false;
    suggestedUrl_.clear();
    errorText_ = res.errorText();
    statusText_ = "파일을 읽지 못했습니다. 아래 오류 안내를 확인하세요.";
    return;
  }
  applyResult(res);
  if (ok) {
    statusText_ = QString("바이패스 모듈을 만들었습니다: %1 — [④ %1 저장]을 "
                          "누르세요.").arg(res.outputName + ".v");
  } else {
    statusText_ = QString("오류 %1건 — Bypass 칸을 고친 뒤 다시 여세요.")
                      .arg(res.errors.size());
  }
}

void BypassAppController::openFile(const QString& pathOrUrl) {
  const QString path = normalizePath(pathOrUrl);
  if (path.isEmpty()) {
    errorText_ = toolbox::formatError(toolbox::ErrorTarget::Settings,
        "파일 열기", "열 파일 경로가 비어 있습니다.",
        "[Excel(.xlsx) 열기]로 파일을 고르세요.");
    pushUi();
    return;
  }
  const QString suffix = QFileInfo(path).suffix().toLower();
  if (suffix != "xlsx") {
    last_ = bypass::BypassResult();
    codeReady_ = false;
    hasFile_ = false;
    fileName_ = QFileInfo(path).fileName();
    suggestedUrl_.clear();
    errorText_ = toolbox::formatError(toolbox::ErrorTarget::Settings,
        fileName_, "Excel(.xlsx) 파일만 지원합니다.",
        "Port Extractor에서 5열 Excel로 내보낸 뒤 열어 주세요.");
    statusText_ = "파일을 읽지 못했습니다. 아래 오류 안내를 확인하세요.";
    pushUi();
    return;
  }
  loadFile(path);
  pushUi();
}
