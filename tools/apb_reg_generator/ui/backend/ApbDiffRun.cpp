#include "backend/ApbDiffController.h"
#include "backend/ApbAppController.h"
#include "diff/MapDiff.h"

void ApbDiffController::runDiff() {
  errorText_.clear();
  entries_.clear();
  headerLines_.clear();
  headerImpact_ = false;
  hasResult_ = false;
  const QString moduleName = apb_ == nullptr
      ? QString() : apb_->ui().value("moduleName").toString();
  const apb::MapDiffResult res =
      apb::MapDiff::compareFiles(oldPath_, newPath_, moduleName);
  if (!res.ok) {
    errorText_ = res.error;
    summaryText_.clear();
    statusText_ = "맵을 비교하지 못했습니다. 아래 오류 안내를 확인하세요.";
    pushUi();
    return;
  }
  for (const apb::DiffEntry& e : res.entries) {
    QVariantMap row;
    row.insert("scope", e.scope);
    row.insert("kind", e.kind);
    row.insert("kindLabel", e.kindLabel);
    row.insert("mark", e.mark);
    row.insert("name", e.name);
    row.insert("before", e.before);
    row.insert("after", e.after);
    row.insert("detail", e.detail);
    row.insert("headerImpact", e.headerImpact);
    entries_.append(row);
  }
  const apb::DiffSummary& s = res.summary;
  summaryText_ = QString("추가 %1 · 삭제 %2 · 주소 이동 %3 · 속성 변경 %4 · "
                         "리셋 변경 %5 · 방향 변경 %6")
                     .arg(s.added).arg(s.removed).arg(s.moved)
                     .arg(s.accessChanged).arg(s.resetChanged)
                     .arg(s.directionChanged);
  headerImpact_ = s.headerImpact;
  headerLines_.clear();
  if (s.headerImpact) {
    headerLines_ << QString("C 헤더 영향 있음 — 매크로 추가 %1 · 변경 %2 · "
                            "삭제 %3").arg(s.headerAdded).arg(s.headerChanged)
                         .arg(s.headerRemoved);
  } else {
    headerLines_ << QStringLiteral("C 헤더 영향 없음 — 기존 매크로가 그대로입니다");
  }
  for (const QString& line : s.headerDetails) { headerLines_ << line; }
  hasResult_ = true;
  statusText_ = entries_.isEmpty()
      ? QStringLiteral("두 맵이 같습니다. 바뀐 항목이 없습니다.")
      : QString("비교 완료: 바뀐 항목 %1건.").arg(s.total());
  pushUi();
}
