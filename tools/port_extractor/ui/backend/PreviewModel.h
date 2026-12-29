#pragma once
#include <QAbstractTableModel>
#include <QByteArray>
#include <QHash>
#include <QString>
#include <vector>
#include "../../core/types/PortInfo.h"

class PreviewModel : public QAbstractTableModel {
  Q_OBJECT
  Q_PROPERTY(int visibleCount READ visibleCount NOTIFY summaryChanged)
  Q_PROPERTY(int totalCount READ totalCount NOTIFY summaryChanged)
  Q_PROPERTY(int concatCount READ concatCount NOTIFY summaryChanged)
  Q_PROPERTY(int checkCount READ checkCount NOTIFY summaryChanged)
  Q_PROPERTY(int normalCount READ normalCount NOTIFY summaryChanged)
  Q_PROPERTY(QString directionFilter READ directionFilter
             NOTIFY filterChanged)
  Q_PROPERTY(QString categoryFilter READ categoryFilter
             NOTIFY filterChanged)
 public:
  enum RoleId {
    DirectionRole = Qt::UserRole + 1, BitDepthRole, NameRole,
    CommentRole, StatusRole, WidthKnownRole, TopNetRole, TopTypeRole,
    ConnectedToRole, CheckNoteRole, CheckLabelRole, CheckKindRole,
    CheckFileRole, CheckFileBaseRole, CheckLineRole, CheckEndLineRole,
    CheckExprRole, ConcatItemsRole, IssueRole
  };
  explicit PreviewModel(QObject* parent = nullptr);
  int rowCount(const QModelIndex& parent = QModelIndex()) const override;
  int columnCount(const QModelIndex& parent = QModelIndex()) const override;
  QVariant data(const QModelIndex& index, int role) const override;
  QHash<int, QByteArray> roleNames() const override;
  Q_INVOKABLE void setSearch(const QString& text);
  Q_INVOKABLE void setDirectionFilter(const QString& dir);
  Q_INVOKABLE void setCategoryFilter(const QString& cat);
  // 보이는 행 번호를 원본 포트 목록의 행 번호로 바꾼다(필터 반영).
  Q_INVOKABLE int sourceRow(int visibleRow) const;
  const vpe::PortInfo* portAt(int visibleRow) const;
  void setPorts(std::vector<vpe::PortInfo> ports);
  int visibleCount() const { return static_cast<int>(visible_.size()); }
  int totalCount() const { return static_cast<int>(ports_.size()); }
  int concatCount() const { return concatCount_; }
  int checkCount() const { return checkCount_; }
  int normalCount() const { return normalCount_; }
  QString directionFilter() const { return direction_; }
  QString categoryFilter() const { return category_; }
 signals:
  void summaryChanged();
  void filterChanged();
 private:
  bool matchesRow(const vpe::PortInfo& p) const;
  void recomputeCounts();
  void rebuildVisible();
  std::vector<vpe::PortInfo> ports_;
  std::vector<int> visible_;
  QString search_, direction_ = "all", category_ = "all";
  int concatCount_ = 0, checkCount_ = 0, normalCount_ = 0;
};
