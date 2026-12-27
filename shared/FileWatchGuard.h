#pragma once
#include <QFileSystemWatcher>
#include <QObject>
#include <QString>
#include <QTimer>

namespace toolbox {

// 파일이 외부에서 저장될 때 디바운스·안정성(크기/mtime 두 번 동일 + 읽기
// 가능)을 확인한 뒤에만 fileStable을 보낸다. 저장 중 부분 쓰기 방어용.
class FileWatchGuard : public QObject {
  Q_OBJECT
 public:
  explicit FileWatchGuard(QObject* parent = nullptr);
  void watchFile(const QString& path);
  void clear();
  QString watchedPath() const { return path_; }
  void setDebounceMs(int ms) { debounce_.setInterval(ms); }

 signals:
  void fileStable(const QString& path);

 private slots:
  void onFsChanged();
  void onDebounce();

 private:
  bool readable(const QString& path);
  void scheduleRetry();

  QFileSystemWatcher watcher_;
  QTimer debounce_;
  QTimer retry_;
  QString path_;
  qint64 lastSize_ = -1;
  qint64 lastMtime_ = -1;
  int sameCount_ = 0;
  int attempts_ = 0;
};

}  // namespace toolbox
