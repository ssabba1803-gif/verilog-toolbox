#include "backend/HierTreeModel.h"
#include <QStringList>

namespace hierui {
namespace {

// 역할 번호 순서와 이름. data()가 QVariantMap의 같은 키를 돌려준다.
const char* const kRoles[] = {"path", "depth", "label", "hasChildren",
                              "expanded", "childCount", "match", "blackbox"};
constexpr int kRoleCount = 8;

}  // namespace

HierTreeModel::HierTreeModel(QObject* parent) : QAbstractListModel(parent) {}

int HierTreeModel::rowCount(const QModelIndex& parent) const {
  if (parent.isValid()) { return 0; }
  return static_cast<int>(rows_.size());
}

QHash<int, QByteArray> HierTreeModel::roleNames() const {
  QHash<int, QByteArray> names;
  for (int i = 0; i < kRoleCount; ++i) {
    names.insert(Qt::UserRole + i, QByteArray(kRoles[i]));
  }
  return names;
}

QVariant HierTreeModel::data(const QModelIndex& index, int role) const {
  if (!index.isValid() || index.row() < 0 ||
      index.row() >= static_cast<int>(rows_.size())) {
    return QVariant();
  }
  const int r = role - Qt::UserRole;
  if (r < 0 || r >= kRoleCount) { return QVariant(); }
  const QVariantMap row = rows_.at(index.row()).toMap();
  return row.value(QString::fromLatin1(kRoles[r]));
}

void HierTreeModel::setRows(QVariantList rows) {
  beginResetModel();
  rows_ = std::move(rows);
  endResetModel();
  emit countChanged();
}

}  // namespace hierui
