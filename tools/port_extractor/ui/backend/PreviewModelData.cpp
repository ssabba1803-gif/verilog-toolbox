#include <QVariantList>
#include <QVariantMap>
#include "PreviewModel.h"
#include "PortCheckLabel.h"
#include "exporter/PortsTable.h"

namespace {
QVariantList concatList(const vpe::PortInfo& p) {
  QVariantList out;
  for (const vpe::TopConcatItem& it : p.concatItems) {
    QVariantMap m;
    m.insert("portBits", QString::fromStdString(it.portBits));
    m.insert("netName", QString::fromStdString(it.netName));
    m.insert("netBits", QString::fromStdString(it.netBits));
    m.insert("bitSource", QString::fromStdString(it.bitSource));
    m.insert("type", QString::fromStdString(it.type));
    out << m;
  }
  return out;
}
}  // namespace

QVariant PreviewModel::data(const QModelIndex& index, int role) const {
  if (!index.isValid()) { return {}; }
  const int row = index.row();
  if (row < 0 || row >= static_cast<int>(visible_.size())) { return {}; }
  const vpe::PortInfo& p = ports_[static_cast<size_t>(visible_[row])];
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
  if (role == CheckLabelRole) { return portCheckLabel(p); }
  if (role == CheckKindRole) {
    return QString::fromStdString(p.checkInfo.kind);
  }
  if (role == CheckFileRole) {
    return QString::fromStdString(p.checkInfo.file);
  }
  if (role == CheckFileBaseRole) {
    return QString::fromStdString(p.checkInfo.fileBase);
  }
  if (role == CheckLineRole) { return p.checkInfo.line; }
  if (role == CheckEndLineRole) { return p.checkInfo.endLine; }
  if (role == CheckExprRole) {
    return QString::fromStdString(p.checkInfo.expr);
  }
  if (role == ConcatItemsRole) { return concatList(p); }
  if (role == IssueRole) { return portHasIssue(p); }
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
