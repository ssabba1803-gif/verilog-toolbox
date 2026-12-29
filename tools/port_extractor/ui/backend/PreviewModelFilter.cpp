#include "PreviewModel.h"
#include "PortCheckLabel.h"

namespace {
bool isConcat(const vpe::PortInfo& p) { return p.topType == "concat"; }

bool matchDir(const vpe::PortInfo& p, const QString& d) {
  if (d.isEmpty() || d == "all") { return true; }
  const QString dir = QString::fromStdString(p.direction);
  return dir.compare(d, Qt::CaseInsensitive) == 0;
}

bool matchCat(const vpe::PortInfo& p, const QString& c) {
  if (c.isEmpty() || c == "all") { return true; }
  if (c == "concat") { return isConcat(p); }
  if (c == "check") { return portHasIssue(p); }
  if (c == "normal") { return !portHasIssue(p) && !isConcat(p); }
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
  concatCount_ = 0;
  checkCount_ = 0;
  normalCount_ = 0;
  for (const vpe::PortInfo& p : ports_) {
    if (p.topType == "concat") { ++concatCount_; }
    if (portHasIssue(p)) {
      ++checkCount_;
      continue;
    }
    if (p.topType == "concat") { continue; }
    ++normalCount_;
  }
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
