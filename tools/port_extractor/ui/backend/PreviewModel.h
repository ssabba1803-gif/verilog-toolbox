#pragma once
#include <QAbstractTableModel>
#include <QByteArray>
#include <QHash>
#include <QString>
#include <QVariantList>
#include <vector>
#include "../../core/types/PortInfo.h"

class PreviewModel : public QAbstractTableModel {
  Q_OBJECT
  Q_PROPERTY(int visibleCount READ visibleCount NOTIFY summaryChanged)
  Q_PROPERTY(int totalCount READ totalCount NOTIFY summaryChanged)
  Q_PROPERTY(int abnormalCount READ abnormalCount NOTIFY summaryChanged)
  Q_PROPERTY(int normalCount READ normalCount NOTIFY summaryChanged)
  Q_PROPERTY(int inputCount READ inputCount NOTIFY summaryChanged)
  Q_PROPERTY(int outputCount READ outputCount NOTIFY summaryChanged)
  Q_PROPERTY(int inoutCount READ inoutCount NOTIFY summaryChanged)
  Q_PROPERTY(QVariantList issues READ issues NOTIFY summaryChanged)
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
  int abnormalCount() const { return abnormalCount_; }
  int normalCount() const { return normalCount_; }
  int inputCount() const { return inputCount_; }
  int outputCount() const { return outputCount_; }
  int inoutCount() const { return inoutCount_; }
  QVariantList issues() const;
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
  int normalCount_ = 0, abnormalCount_ = 0;
  int inputCount_ = 0, outputCount_ = 0, inoutCount_ = 0;
};
