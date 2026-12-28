#include "backend/HierAppController.h"

void HierAppController::resetTreeState() {
  depthLimit_ = -1;
  search_.clear();
  expanded_.clear();
  for (const hv::HierarchyNode& n : result_.nodes) {
    if (n.childCount > 0) { expanded_.insert(n.fullPath); }
  }
}

QStringList HierAppController::depthOptions() const {
  int maxD = 5;
  if (result_.ok && result_.maxDepth > maxD) { maxD = result_.maxDepth; }
  QStringList out;
  out.push_back(QStringLiteral("전체"));
  for (int d = 1; d <= maxD; ++d) { out.push_back(QString::number(d)); }
  return out;
}

void HierAppController::setDisplayDepth(int depth) {
  const int limit = depth <= 0 ? -1 : depth;
  depthLimit_ = limit;
  search_.clear();
  expanded_.clear();
  for (const hv::HierarchyNode& n : result_.nodes) {
    if (n.childCount <= 0) { continue; }
    if (limit < 0 || n.depth < limit) { expanded_.insert(n.fullPath); }
  }
  ui_.remove("_rowsValid");
  pushUi();
}

void HierAppController::toggleTreeNode(const QString& path) {
  const std::string key = path.toStdString();
  if (expanded_.count(key) > 0) {
    expanded_.erase(key);
    ui_.remove("_rowsValid");
    pushUi();
    return;
  }
  expanded_.insert(key);
  ui_.remove("_rowsValid");
  pushUi();
}

void HierAppController::setTreeSearch(const QString& text) {
  search_ = text.trimmed();
  ui_.remove("_rowsValid");
  pushUi();
}
