#pragma once
#include <QAbstractListModel>
#include <QHash>
#include <QVariantList>

namespace hierui {

// 계층 트리 미리보기 행 목록. 행별 시그널 대신 setRows에서
// beginResetModel/endResetModel로 한 번에 바꿔 큰 트리도 비용이 일정하다.
class HierTreeModel : public QAbstractListModel {
  Q_OBJECT
  Q_PROPERTY(int count READ count NOTIFY countChanged)
 public:
  explicit HierTreeModel(QObject* parent = nullptr);
  int rowCount(const QModelIndex& parent = QModelIndex()) const override;
  QVariant data(const QModelIndex& index, int role) const override;
  QHash<int, QByteArray> roleNames() const override;
  void setRows(QVariantList rows);
  int count() const { return static_cast<int>(rows_.size()); }
 signals:
  void countChanged();

 private:
  QVariantList rows_;
};

}  // namespace hierui
