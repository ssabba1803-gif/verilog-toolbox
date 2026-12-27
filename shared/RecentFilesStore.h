#pragma once
#include <QObject>
#include <QString>
#include <QStringList>
#include <QVariantList>

namespace toolbox {

// 도구별 최근 연 파일 목록(최대 10개)을 QSettings에 저장한다.
// 없는 파일도 목록에 남겨 "(이동/삭제됨)"으로 보여 주고, 클릭 시 정리한다.
class RecentFilesStore : public QObject {
  Q_OBJECT
 public:
  explicit RecentFilesStore(const QString& key, QObject* parent = nullptr);
  QVariantList entries() const;
  QStringList paths() const { return items_; }
  void add(const QString& pathOrUrl);
  void remove(const QString& pathOrUrl);
  QStringList pruneMissing();
  static QString localPath(const QString& pathOrUrl);
  static QString displayName(const QString& path);

 signals:
  void changed();

 private:
  void save();
  QString settingsKey() const;

  QString key_;
  QStringList items_;
};

}  // namespace toolbox
