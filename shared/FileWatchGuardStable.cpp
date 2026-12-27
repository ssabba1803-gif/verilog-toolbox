#include "FileWatchGuard.h"
#include <QFile>
#include <QFileInfo>

namespace toolbox {
namespace {
constexpr int kStableSamples = 2;
constexpr int kMaxAttempts = 20;
}

void FileWatchGuard::onFsChanged() {
  if (path_.isEmpty()) { return; }
  attempts_ = 0;
  sameCount_ = 0;
  debounce_.start();
}

bool FileWatchGuard::readable(const QString& path) {
  if (QFileInfo(path).isDir()) { return true; }
  QFile file(path);
  if (!file.open(QIODevice::ReadOnly)) { return false; }
  file.close();
  return true;
}

void FileWatchGuard::scheduleRetry() {
  if (attempts_ >= kMaxAttempts) { return; }
  ++attempts_;
  sameCount_ = 0;
  retry_.start();
}

// 저장 중 부분 쓰기를 피하려고 크기·mtime이 연속 두 번 같고 읽을 수 있을
// 때만 fileStable을 보낸다.
void FileWatchGuard::onDebounce() {
  const QFileInfo info(path_);
  const bool isDir = info.isDir();
  if (!info.exists() || (!isDir && !info.isFile()) || !readable(path_)) {
    scheduleRetry();
    return;
  }
  const qint64 size = isDir ? 0 : info.size();
  const qint64 mtime = isDir ? 0 : info.lastModified().toMSecsSinceEpoch();
  if (size == lastSize_ && mtime == lastMtime_) { ++sameCount_; }
  else {
    lastSize_ = size;
    lastMtime_ = mtime;
    sameCount_ = 0;
  }
  if (sameCount_ < kStableSamples) {
    scheduleRetry();
    return;
  }
  const QString done = path_;
  lastSize_ = -1;
  lastMtime_ = -1;
  if (!watcher_.files().contains(done)) { watcher_.addPath(done); }
  emit fileStable(done);
}

}  // namespace toolbox
