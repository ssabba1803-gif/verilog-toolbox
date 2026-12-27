#include "FileWatchGuard.h"
#include <QFile>
#include <QFileInfo>

namespace toolbox {
namespace {
constexpr int kDebounceMs = 350;
}

FileWatchGuard::FileWatchGuard(QObject* parent) : QObject(parent) {
  debounce_.setSingleShot(true);
  debounce_.setInterval(kDebounceMs);
  retry_.setSingleShot(true);
  retry_.setInterval(150);
  connect(&debounce_, &QTimer::timeout, this, &FileWatchGuard::onDebounce);
  connect(&retry_, &QTimer::timeout, this, &FileWatchGuard::onDebounce);
  connect(&watcher_, &QFileSystemWatcher::fileChanged,
          this, &FileWatchGuard::onFsChanged);
  connect(&watcher_, &QFileSystemWatcher::directoryChanged,
          this, &FileWatchGuard::onFsChanged);
}

void FileWatchGuard::watchFile(const QString& path) {
  clear();
  path_ = path;
  if (path_.isEmpty()) { return; }
  const QFileInfo info(path_);
  watcher_.addPath(path_);
  watcher_.addPath(info.absolutePath());
}

void FileWatchGuard::clear() {
  debounce_.stop();
  retry_.stop();
  path_.clear();
  lastSize_ = -1;
  lastMtime_ = -1;
  sameCount_ = 0;
  attempts_ = 0;
  if (!watcher_.files().isEmpty()) {
    watcher_.removePaths(watcher_.files());
  }
  if (!watcher_.directories().isEmpty()) {
    watcher_.removePaths(watcher_.directories());
  }
}

}  // namespace toolbox
