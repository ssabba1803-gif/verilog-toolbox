#include "PreviewModel.h"
#include <QVariantMap>
#include "PortCheckLabel.h"

namespace {
bool matchDir(const vpe::PortInfo& p, const QString& d) {
  if (d.isEmpty() || d == "all") { return true; }
  const QString dir = QString::fromStdString(p.direction);
  return dir.compare(d, Qt::CaseInsensitive) == 0;
}

// 상태 요약은 전체 / 정상 / 비정상(점검·경고·폭 미상)만 둔다.
bool matchCat(const vpe::PortInfo& p, const QString& c) {
  if (c.isEmpty() || c == "all") { return true; }
  if (c == "abnormal" || c == "check") { return portHasIssue(p); }
  if (c == "normal") { return !portHasIssue(p); }
  return true;
}
}  // namespace

bool PreviewModel::matchesRow(const vpe::PortInfo& p) const {
  if (!matchDir(p, direction_)) { return false; }
  if (!matchCat(p, category_)) { return false; }
  if (search_.isEmpty()) { return true; }
  const QString name = QString::fromStdString(p.name);
  if (name.contains(search_, Qt::CaseInsensitive)) { return true; }
  const QString net = QString::fromStdString(p.topNetName);
  return net.contains(search_, Qt::CaseInsensitive);
}

void PreviewModel::recomputeCounts() {
  normalCount_ = 0;
  abnormalCount_ = 0;
  inputCount_ = 0;
  outputCount_ = 0;
  inoutCount_ = 0;
  for (const vpe::PortInfo& p : ports_) {
    if (p.direction == "output") { ++outputCount_; }
    else if (p.direction == "inout") { ++inoutCount_; }
    else { ++inputCount_; }
    if (portHasIssue(p)) { ++abnormalCount_; } else { ++normalCount_; }
  }
}

// 하단 오류·점검 목록: 원본 포트 순서(index)를 그대로 담는다.
QVariantList PreviewModel::issues() const {
  QVariantList out;
  for (size_t i = 0; i < ports_.size(); ++i) {
    const vpe::PortInfo& p = ports_[i];
    if (!portHasIssue(p)) { continue; }
    QVariantMap m;
    m.insert("index", static_cast<int>(i));
    m.insert("name", QString::fromStdString(p.name));
    m.insert("direction", QString::fromStdString(p.direction));
    m.insert("label", portCheckLabel(p));
    QString note = QString::fromStdString(p.checkNote);
    if (note.isEmpty()) { note = QString::fromStdString(p.warning); }
    if (note.isEmpty() && !p.widthKnown) {
      note = QStringLiteral("비트 폭을 확정하지 못했습니다.");
    }
    m.insert("note", note);
    m.insert("file", QString::fromStdString(p.checkInfo.fileBase));
    m.insert("line", p.checkInfo.line);
    m.insert("endLine", p.checkInfo.endLine);
    out << m;
  }
  return out;
}

void PreviewModel::setDirectionFilter(const QString& dir) {
  const QString v = dir.trimmed().isEmpty()
      ? QStringLiteral("all") : dir.trimmed().toLower();
  if (v == direction_) { return; }
  direction_ = v;
  beginResetModel();
  rebuildVisible();
  endResetModel();
  emit filterChanged();
  emit summaryChanged();
}

void PreviewModel::setCategoryFilter(const QString& cat) {
  const QString v = cat.trimmed().isEmpty()
      ? QStringLiteral("all") : cat.trimmed().toLower();
  if (v == category_) { return; }
  category_ = v;
  beginResetModel();
  rebuildVisible();
  endResetModel();
  emit filterChanged();
  emit summaryChanged();
}
