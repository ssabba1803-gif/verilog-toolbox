#include "PreviewModel.h"
#include "PortCheckLabel.h"

PreviewModel::PreviewModel(QObject* parent) : QAbstractTableModel(parent) {}

int PreviewModel::rowCount(const QModelIndex& p) const {
  return p.isValid() ? 0 : static_cast<int>(visible_.size());
}

int PreviewModel::columnCount(const QModelIndex& p) const {
  return p.isValid() ? 0 : 7;
}

QHash<int, QByteArray> PreviewModel::roleNames() const {
  return {{DirectionRole, "direction"}, {BitDepthRole, "bitDepth"},
          {NameRole, "name"}, {CommentRole, "comment"},
          {StatusRole, "status"}, {WidthKnownRole, "widthKnown"},
          {TopNetRole, "topNet"}, {TopTypeRole, "topType"},
          {ConnectedToRole, "connectedTo"}, {CheckNoteRole, "checkNote"},
          {CheckLabelRole, "checkLabel"}, {CheckKindRole, "checkKind"},
          {CheckFileRole, "checkFile"}, {CheckFileBaseRole, "checkFileBase"},
          {CheckLineRole, "checkLine"}, {CheckEndLineRole, "checkEndLine"},
          {CheckExprRole, "checkExpr"}, {ConcatItemsRole, "concatItems"},
          {IssueRole, "issue"}};
}

void PreviewModel::setSearch(const QString& text) {
  search_ = text.trimmed();
  beginResetModel();
  rebuildVisible();
  endResetModel();
  emit summaryChanged();
}

void PreviewModel::setPorts(std::vector<vpe::PortInfo> ports) {
  beginResetModel();
  ports_ = std::move(ports);
  recomputeCounts();
  rebuildVisible();
  endResetModel();
  emit summaryChanged();
}

int PreviewModel::sourceRow(int visibleRow) const {
  if (visibleRow < 0 || visibleRow >= static_cast<int>(visible_.size())) {
    return -1;
  }
  return visible_[visibleRow];
}

const vpe::PortInfo* PreviewModel::portAt(int visibleRow) const {
  const int src = sourceRow(visibleRow);
  if (src < 0) { return nullptr; }
  return &ports_[static_cast<size_t>(src)];
}

void PreviewModel::rebuildVisible() {
  visible_.clear();
  for (size_t i = 0; i < ports_.size(); ++i) {
    if (!matchesRow(ports_[i])) { continue; }
    visible_.push_back(static_cast<int>(i));
  }
}
