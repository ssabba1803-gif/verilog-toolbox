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
  const bool ok = QFileInfo(path).suffix().toLower() == QLatin1String("v")
      ? bypass::buildFromVerilog(path, res)
      : bypass::buildFromExcel(path, res);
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
        "[Verilog 열기] 또는 [Excel 열기]로 파일을 고르세요.");
    pushUi();
    return;
  }
  const QString suffix = QFileInfo(path).suffix().toLower();
  if (suffix != "v" && suffix != "xlsx") {
    errorText_ = toolbox::formatError(toolbox::ErrorTarget::Settings,
        QFileInfo(path).fileName(), "지원하지 않는 파일 형식입니다.",
        "Verilog(.v) 또는 Excel(.xlsx: 5열/6열 Bypass)만 열 수 있습니다.");
    statusText_ = "파일을 읽지 못했습니다. 아래 오류 안내를 확인하세요.";
    pushUi();
    return;
  }
  loadFile(path);
  pushUi();
}
