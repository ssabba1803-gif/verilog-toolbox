#include "backend/TopAppController.h"
#include "builder/TopBuilder.h"

namespace {

void dropEmptyFileEdits(top::RowEditMap& edits, const QString& file) {
  if (edits.value(file).isEmpty()) { edits.remove(file); }
}

const top::InputRow* findSourceRow(const top::BuildResult& last,
                                   const QString& file, int row) {
  for (const top::ModuleSource& def : last.sources) {
    if (def.fileName != file) { continue; }
    for (const top::InputRow& r : def.rows) {
      if (r.excelRow == row) { return &r; }
    }
  }
  return nullptr;
}

}  // namespace

void TopAppController::setCheckFilter(const QString& filter) {
  if (filter != "all" && filter != "unconnected" && filter != "error") {
    return;
  }
  checkFilter_ = filter;
  pushUi();
}

void TopAppController::setRowFields(const QString& file, int row,
                                    const QString& net,
                                    const QString& type) {
  if (!hasFolder_) { return; }
  const top::InputRow* src = findSourceRow(last_, file, row);
  if (src == nullptr) { return; }
  const auto fit = rowEdits_.constFind(file);
  const bool had = fit != rowEdits_.constEnd() &&
                   fit.value().contains(row);
  top::RowEdit edit;
  if (had) {
    edit = fit.value().value(row);
  } else {
    edit.origNet = src->topNet;
    edit.origType = src->topType;
  }
  edit.topNet = net.trimmed();
  edit.topType = type.trimmed();
  if (edit.topNet == edit.origNet && edit.topType == edit.origType) {
    rowEdits_[file].remove(row);
    dropEmptyFileEdits(rowEdits_, file);
  } else {
    rowEdits_[file].insert(row, edit);
  }
  rebuildForEdit();
}

void TopAppController::resetRowEdit(const QString& file, int row) {
  rowEdits_[file].remove(row);
  dropEmptyFileEdits(rowEdits_, file);
  rebuildForEdit();
}

void TopAppController::discardEdits() {
  if (rowEdits_.isEmpty()) { return; }
  rowEdits_.clear();
  if (!hasFolder_) { pushUi(); return; }
  applyBuild(top::buildFromFolder(folderPath_, topName_, instOpts_,
                                  rowEdits_));
  statusText_ = "수정한 Top Net Name / Top Type을 모두 되돌렸습니다.";
  pushUi();
}

void TopAppController::rebuildForEdit() {
  if (!hasFolder_) { return; }
  applyBuild(top::buildFromFolder(folderPath_, topName_, instOpts_,
                                  rowEdits_));
  int edited = 0;
  for (const top::FileRowEdits& f : rowEdits_) {
    edited += static_cast<int>(f.size());
  }
  statusText_ = QString("연결 점검을 다시 계산했습니다: 남은 차단 오류 %1건 · "
                        "저장 전 수정 %2행")
                    .arg(last_.errors.size()).arg(edited);
  pushUi();
}
