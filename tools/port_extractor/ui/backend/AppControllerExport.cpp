#include "VpeAppController.h"
#include <QDesktopServices>
#include <QFileInfo>
#include <QUrl>
#include "../../core/exporter/ClipboardEncoder.h"
#include "../../core/file_guard/TimeStamp.h"
#include "ErrorHint.h"
#include "ClipboardCopier.h"
#include "VpeFolderController.h"

void VpeAppController::saveNow() {
  if (busy_ || result_.status == "error" || result_.modules.empty()) { return; }
  const bool resave = result_.saved;
  std::string err;
  bool ok = vpe::saveExtractOutputs(config_, result_, vpe::nowStamp(), err);
  if (!ok) {
    errorText_ = toolbox::formatError(
        toolbox::ErrorTarget::Environment,
        QFileInfo(inputPath_).fileName(), QString::fromStdString(err),
        "저장 폴더 권한과 파일이 Excel에서 열려 있지 않은지, 경로가 260자를 "
        "넘지 않는지 확인하세요.");
    appendLog(errorText_);
    notifyToast("저장 실패 · " + QFileInfo(excelPath_).fileName(), false);
    return;
  }
  canSave_ = true;
  errorText_.clear();
  excelPath_ = QString::fromStdString(result_.outputs.xlsx);
  folderPath_ = QFileInfo(excelPath_).absolutePath();
  // 다음 저장의 기본 폴더 = 마지막으로 Excel을 저장한 폴더.
  config_.outputDir = folderPath_.toStdString();
  settings_.setOutputDir(folderPath_);
  setStep(5, "done");
  appendLog((resave ? "다시 저장 완료: " : "저장 완료: ") + excelPath_);
  notifyToast(QString("저장 완료 · %1  ·  %2")
                  .arg(QFileInfo(excelPath_).fileName(), folderPath_));
  emit stepsChanged();
}

// 상단 저장 아이콘: 현재 화면(단일 파일 결과 또는 폴더 일괄)에 맞게 저장한다.
void VpeAppController::saveCurrent() {
  if (busy_ || folder_->ui().value("busy").toBool()) { return; }
  if (screen_ == "folder") { folder_->saveBatch(); return; }
  saveNow();
}

void VpeAppController::selectRows(const QVariantList& rows) {
  selectedRows_.clear();
  for (const QVariant& v : rows) { selectedRows_.append(v.toInt()); }
}

void VpeAppController::copyRows(bool includeHeader) {
  if (result_.modules.empty()) { return; }
  if (currentModule_ >= static_cast<int>(result_.modules.size())) { return; }
  // QML 선택 행은 검색 필터가 적용된 보이는 행 번호다. 원래 행으로 바꾼다.
  std::vector<int> rows;
  for (int i : selectedRows_) {
    const int src = preview_->sourceRow(i);
    if (src >= 0) { rows.push_back(src); }
  }
  const vpe::ModuleInfo& m = result_.modules[currentModule_];
  const bool all = selectedRows_.empty();
  if (!all && rows.empty()) { return; }
  std::string tsv = vpe::encodePortsTsv(m, rows, includeHeader);
  std::string html = vpe::encodeHtmlTable(m, rows, includeHeader);
  ClipboardCopier::copyRichText(QString::fromStdString(tsv),
                                QString::fromStdString(html));
  copyNote_ = QString("%1 복사됨(표 서식 포함): %2행")
      .arg(all ? "전체" : "선택")
      .arg(all ? m.ports.size() : rows.size());
  appendLog(copyNote_);
  pushUi();
}

void VpeAppController::openPath(const QString& kind) {
  QString target = kind == "excel" ? excelPath_ : folderPath_;
  if (target.isEmpty()) { return; }
  QDesktopServices::openUrl(QUrl::fromLocalFile(target));
}
