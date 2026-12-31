#include <QFile>
#include <QFileInfo>
#include "ErrorHint.h"
#include "backend/StubAppController.h"
#include "classify/StubClassify.h"
#include "generator/StubGenerator.h"
#include "parser/StubParser.h"

void StubAppController::openFile(const QString& pathOrUrl) {
  const QString path = normalizePath(pathOrUrl);
  if (path.isEmpty()) { return; }
  QFile file(path);
  if (!file.open(QIODevice::ReadOnly)) {
    errorText_ = toolbox::formatError(
        toolbox::ErrorTarget::Environment, QFileInfo(path).fileName(),
        QStringLiteral("파일을 읽을 수 없습니다."),
        QStringLiteral("경로와 읽기 권한을 확인하세요."));
    statusText_ = QStringLiteral("파일을 열지 못했습니다.");
    hasFile_ = false;
    code_.clear();
    notifyToast(QStringLiteral("생성 실패 · %1").arg(QFileInfo(path).fileName()),
                false);
    return;
  }
  const QString text = QString::fromUtf8(file.readAll());
  file.close();
  loadDesign(path, text);
}

void StubAppController::loadDesign(const QString& path, const QString& text) {
  design_ = stub::StubDesign();
  inputPath_ = path;
  fileName_ = QFileInfo(path).fileName();
  savedPath_.clear();
  if (!stub::parseModule(text, design_)) {
    errorText_ = toolbox::formatError(
        toolbox::ErrorTarget::VerilogCode, fileName_, design_.error,
        QStringLiteral("module 헤더와 포트 목록(ANSI/비ANSI)이 있는 "
                       ".v 파일인지 확인하세요."));
    statusText_ = QStringLiteral("Verilog 모듈을 해석하지 못했습니다.");
    hasFile_ = false;
    code_.clear();
    notifyToast(QStringLiteral("생성 실패 · %1").arg(fileName_), false);
    return;
  }
  stub::classifyDefaults(design_);
  clock_ = design_.autoClock;
  reset_ = design_.autoReset;
  resetActiveLow_ = design_.autoResetActiveLow;
  hasFile_ = true;
  errorText_.clear();
  statusText_ = QStringLiteral(
      "모듈 %1 — 포트 %2개 · 출력 %3개 · 클럭 %4 · 리셋 %5")
      .arg(design_.moduleName)
      .arg(design_.ports.size())
      .arg(design_.outputs.size())
      .arg(clock_.isEmpty() ? QStringLiteral("없음") : clock_)
      .arg(reset_.isEmpty() ? QStringLiteral("없음") : reset_);
  regenerate();
  pushUi();
}

void StubAppController::regenerate() {
  if (!design_.ok || !hasFile_) {
    code_.clear();
    return;
  }
  stub::GenOptions opt;
  opt.clock = clock_;
  opt.reset = reset_;
  opt.resetActiveLow = resetActiveLow_;
  opt.outputs = design_.outputs;
  opt.sourceLabel = fileName_;
  code_ = stub::generateStub(design_, opt);
}
