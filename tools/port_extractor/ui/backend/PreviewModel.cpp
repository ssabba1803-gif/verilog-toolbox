#include "PreviewModel.h"
#include "../../core/exporter/PortsTable.h"

PreviewModel::PreviewModel(QObject* parent) : QAbstractTableModel(parent) {}

int PreviewModel::rowCount(const QModelIndex& p) const {
  return p.isValid() ? 0 : static_cast<int>(visible_.size());
}

int PreviewModel::columnCount(const QModelIndex& p) const {
  return p.isValid() ? 0 : 7;
}

QVariant PreviewModel::data(const QModelIndex& index, int role) const {
  if (!index.isValid()) { return {}; }
  const int row = index.row();
  if (row < 0 || row >= static_cast<int>(visible_.size())) { return {}; }
  const vpe::PortInfo& p = ports_[visible_[row]];
  const QString depth = QString::fromStdString(vpe::bitDepthText(p));
  if (role == DirectionRole) {
    return QString::fromStdString(p.direction);
  }
  if (role == BitDepthRole) { return depth; }
  if (role == NameRole) { return QString::fromStdString(p.name); }
  if (role == CommentRole) { return QString::fromStdString(p.comment); }
  if (role == StatusRole) { return QString::fromStdString(p.warning); }
  if (role == WidthKnownRole) { return p.widthKnown; }
  if (role == TopNetRole) { return QString::fromStdString(p.topNetName); }
  if (role == TopTypeRole) { return QString::fromStdString(p.topType); }
  if (role == ConnectedToRole) {
    return QString::fromStdString(p.connectedTo);
  }
  if (role == CheckNoteRole) {
    return QString::fromStdString(p.checkNote);
  }
  if (role != Qt::DisplayRole) { return {}; }
  if (index.column() == 0) { return QString::fromStdString(p.direction); }
  if (index.column() == 1) { return depth; }
  if (index.column() == 2) { return QString::fromStdString(p.name); }
  if (index.column() == 3) { return QString::fromStdString(p.topNetName); }
  if (index.column() == 4) { return QString::fromStdString(p.topType); }
  if (index.column() == 5) {
    return QString::fromStdString(p.connectedTo);
  }
  if (index.column() == 6) {
    return QString::fromStdString(p.checkNote);
  }
  return {};
}

QHash<int, QByteArray> PreviewModel::roleNames() const {
  return {{DirectionRole, "direction"}, {BitDepthRole, "bitDepth"},
          {NameRole, "name"}, {CommentRole, "comment"},
          {StatusRole, "status"}, {WidthKnownRole, "widthKnown"},
          {TopNetRole, "topNet"}, {TopTypeRole, "topType"},
          {ConnectedToRole, "connectedTo"}, {CheckNoteRole, "checkNote"}};
}

void PreviewModel::setSearch(const QString& text) {
  search_ = text.trimmed();
  beginResetModel();
  rebuildVisible();
  endResetModel();
}

void PreviewModel::setPorts(std::vector<vpe::PortInfo> ports) {
  beginResetModel();
  ports_ = std::move(ports);
  rebuildVisible();
  endResetModel();
}

int PreviewModel::sourceRow(int visibleRow) const {
  if (visibleRow < 0 || visibleRow >= static_cast<int>(visible_.size())) {
    return -1;
  }
  return visible_[visibleRow];
}

void PreviewModel::rebuildVisible() {
  visible_.clear();
  std::string needle = search_.toStdString();
  for (size_t i = 0; i < ports_.size(); ++i) {
    if (!needle.empty() &&
        ports_[i].name.find(needle) == std::string::npos) {
      continue;
    }
    visible_.push_back(static_cast<int>(i));
  }
}
