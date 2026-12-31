#include "backend/TbAppController.h"
#include <QFileInfo>
#include "ErrorHint.h"
#include "generator/TbGenerator.h"
#include "parser/TbVpeParser.h"
#include "parser/TbXlsxParser.h"

void TbAppController::clearDesign() {
  design_ = tb::TbDesign();
  inputPath_.clear();
  fileName_.clear();
  code_.clear();
  codeReady_ = false;
  hasFile_ = false;
  savedPath_.clear();
  suggestedUrl_.clear();
  clockName_.clear();
  resetName_.clear();
  clockOverride_.clear();
  resetOverride_.clear();
  polarityOverride_ = false;
  fromExcel_ = false;
  reloadNote_.clear();
  watcher_.clear();
}

void TbAppController::openFile(const QString& pathOrUrl) {
  const QString path = normalizePath(pathOrUrl);
  if (path.isEmpty()) {
    clearDesign();
    errorText_ = toolbox::formatError(
        toolbox::ErrorTarget::Settings, "파일 열기",
        "열 파일 경로가 비어 있습니다.",
        "[Verilog 열기] 또는 [Excel 열기]로 파일을 고르세요.");
    notifyToast(QStringLiteral("생성 실패 · 열 파일 경로가 비어 있습니다"), false);
    return;
  }
  const QFileInfo info(path);
  const QString suffix = info.suffix().toLower();
  tb::TbDesign design;
  QString err;
  bool ok = false;
  if (!info.isFile()) {
    err = toolbox::formatError(
        toolbox::ErrorTarget::Environment, info.fileName(),
        "파일을 찾을 수 없습니다(이동/삭제됨이거나 폴더).",
        "Verilog(.v/.sv) 또는 Excel(.xlsx) 파일을 다시 고르세요.");
  } else if (suffix == QLatin1String("v") || suffix == QLatin1String("sv")) {
    ok = tb::parseVerilogFile(path, design, err);
  } else if (suffix == QLatin1String("xlsx")) {
    ok = tb::parseXlsxFile(path, design, err);
  } else {
    err = toolbox::formatError(
        toolbox::ErrorTarget::Settings, info.fileName(),
        "지원하지 않는 파일 형식입니다.",
        "Verilog(.v/.sv) 또는 Port Extractor 5열 Excel(.xlsx)만 열 수 있습니다.");
  }
  if (!ok) {
    clearDesign();
    errorText_ = err;
    statusText_ = "파일을 읽지 못했습니다. 아래 오류 안내를 확인하세요.";
    notifyToast(QStringLiteral("생성 실패 · %1").arg(info.fileName()), false);
    return;
  }
  loadDesign(path, design);
}

void TbAppController::loadDesign(const QString& path,
                                 const tb::TbDesign& design) {
  design_ = design;
  inputPath_ = path;
  fileName_ = QFileInfo(path).fileName();
  fromExcel_ = design.fromExcel;
  hasFile_ = true;
  clockOverride_.clear();
  resetOverride_.clear();
  polarityOverride_ = false;
  reloadNote_.clear();
  savedPath_.clear();
  recent_.add(path);
  if (autoReload_) { watcher_.watchFile(path); }
  else { watcher_.clear(); }
  regenerate();
  if (codeReady_) {
    statusText_ = QString("테스트벤치 틀을 만들었습니다: tb_%1.v — 클럭·리셋을 "
                          "확인한 뒤 [tb_*.v 저장]을 누르세요.")
                      .arg(design_.moduleName);
    notifyToast(QStringLiteral("생성 완료 · tb_%1.v  ·  %2")
                    .arg(design_.moduleName,
                         QFileInfo(inputPath_).absolutePath()));
    return;
  }
  notifyToast(QStringLiteral("생성 실패 · %1").arg(fileName_), false);
}
