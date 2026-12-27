#include "RecentFilesStore.h"
#include <QDir>
#include <QFileInfo>
#include <QSettings>
#include <QUrl>

namespace toolbox {
namespace {
constexpr int kMaxRecent = 10;
constexpr int kMaxPathChars = 1024;
}

RecentFilesStore::RecentFilesStore(const QString& key, QObject* parent)
    : QObject(parent), key_(key) {
  items_ = QSettings().value(settingsKey()).toStringList();
  if (items_.size() > kMaxRecent) { items_ = items_.mid(0, kMaxRecent); }
}

QString RecentFilesStore::settingsKey() const {
  return QStringLiteral("recentFiles/") + key_;
}

QString RecentFilesStore::localPath(const QString& pathOrUrl) {
  const QUrl url(pathOrUrl);
  if (url.isLocalFile()) { return url.toLocalFile(); }
  return pathOrUrl;
}

QString RecentFilesStore::displayName(const QString& path) {
  return QFileInfo(path).fileName();
}

QVariantList RecentFilesStore::entries() const {
  QVariantList out;
  for (const QString& path : items_) {
    const QFileInfo info(path);
    QVariantMap entry;
    entry.insert(QStringLiteral("path"), path);
    entry.insert(QStringLiteral("name"), info.fileName());
    entry.insert(QStringLiteral("dir"), QDir::toNativeSeparators(
                     info.absolutePath()));
    entry.insert(QStringLiteral("exists"), info.exists());
    out.append(entry);
  }
  return out;
}

void RecentFilesStore::add(const QString& pathOrUrl) {
  const QString path = localPath(pathOrUrl);
  const bool ok = !path.isEmpty() && path.size() <= kMaxPathChars;
  bool hasCtrl = false;
  for (const QChar c : path) {
    if (c.unicode() < 0x20 || c.unicode() == 0x7F) { hasCtrl = true; }
  }
  if (!ok || hasCtrl) { return; }
  items_.removeAll(path);
  items_.prepend(path);
  if (items_.size() > kMaxRecent) { items_ = items_.mid(0, kMaxRecent); }
  save();
  emit changed();
}

void RecentFilesStore::remove(const QString& pathOrUrl) {
  const QString path = localPath(pathOrUrl);
  if (!items_.removeAll(path)) { return; }
  save();
  emit changed();
}

QStringList RecentFilesStore::pruneMissing() {
  QStringList removed;
  for (int i = items_.size() - 1; i >= 0; --i) {
    if (QFileInfo::exists(items_.at(i))) { continue; }
    removed << items_.at(i);
    items_.removeAt(i);
  }
  if (removed.isEmpty()) { return removed; }
  save();
  emit changed();
  return removed;
}

void RecentFilesStore::save() {
  QSettings().setValue(settingsKey(), items_);
}

}  // namespace toolbox
