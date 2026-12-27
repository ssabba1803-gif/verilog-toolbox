#include "VpeAppController.h"
#include <QFileInfo>
#include "DiagKorean.h"
#include "ErrorHint.h"

void VpeAppController::searchPorts(const QString& text) {
  selectedRows_.clear();
  preview_->setSearch(text);
}

QString VpeAppController::firstErrorMessage() {
  for (const vpe::Diagnostic& d : result_.diagnostics) {
    if (d.severity != vpe::Severity::Error) { continue; }
    const QString file = QFileInfo(inputPath_).fileName();
    const QString where = d.line > 0
        ? QString("%1:%2").arg(file).arg(d.line) : file;
    const QString fix = d.fixHint.empty()
        ? QStringLiteral(".v 파일의 해당 줄을 확인하세요")
        : QString::fromStdString(d.fixHint);
    const QString cause = toolbox::koreanDiagCause(
        QString::fromStdString(d.code),
        QString::fromStdString(d.message));
    return toolbox::formatError(toolbox::ErrorTarget::VerilogCode, where,
                                cause, fix);
  }
  return toolbox::formatError(
      toolbox::ErrorTarget::VerilogCode, QFileInfo(inputPath_).fileName(),
      "알 수 없는 분석 오류입니다.",
      ".v 파일 문법을 확인하거나 [오류 복사]로 내용을 전달해 주세요.");
}

void VpeAppController::openModuleChoice() {
  moduleChoiceOpen_ = true;
  candidates_.clear();
  for (const std::string& c : result_.candidateModules) {
    candidates_ << QString::fromStdString(c);
  }
  for (const vpe::ModuleInfo& m : result_.modules) {
    candidates_ << QString::fromStdString(m.name);
  }
  pushUi();
}
