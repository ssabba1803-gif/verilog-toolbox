#include "TempCleanup.h"
#include <QCoreApplication>
#include <QDateTime>
#include <QDir>
#include <QFile>
#include <QFileInfo>
#include <QFileInfoList>

namespace toolbox {
namespace {

const char* const kDirPrefixes[] = {
    "verilog-toolbox-st-", "verilog-toolbox-top-",
    "verilog-toolbox-vpe-", "verilog_toolbox_tb_"};

bool allDigits(const QString& s) {
  if (s.isEmpty()) { return false; }
  for (const QChar c : s) {
    if (!c.isDigit()) { return false; }
  }
  return true;
}

// 미리보기 폴더 "<접두사><PID>"면 PID를 채우고 true.
bool previewDirPid(const QString& name, qint64* pid) {
  for (const char* prefix : kDirPrefixes) {
    const QString p = QLatin1String(prefix);
    if (!name.startsWith(p)) { continue; }
    const QString tail = name.mid(p.size());
    if (!allDigits(tail)) { return false; }
    *pid = tail.toLongLong();
    return true;
  }
  return false;
}

bool isTempFileName(const QString& name) {
  return (name.startsWith(QLatin1String(".topbuilder_")) &&
          name.endsWith(QLatin1String(".tmp"))) ||
         (name.startsWith(QLatin1String("top_edit_")) &&
          name.endsWith(QLatin1String(".xlsx"))) ||
         (name.startsWith(QLatin1String("vt_st_")) &&
          name.endsWith(QLatin1String(".pptx")));
}

bool isOldPreviewDir(const QString& name, const TempCleanupOptions& opt) {
  qint64 pid = -1;
  if (!previewDirPid(name, &pid)) { return false; }
  return opt.currentPid <= 0 || pid != opt.currentPid;
}

bool isStaleCandidate(const QFileInfo& fi, const TempCleanupOptions& opt,
                      qint64 now) {
  const bool candidate = fi.isDir()
      ? isOldPreviewDir(fi.fileName(), opt)
      : isTempFileName(fi.fileName());
  if (!candidate) { return false; }
  return now - fi.lastModified().toSecsSinceEpoch() >= opt.maxAgeSec;
}

}  // namespace

int cleanupStaleTempFiles(const TempCleanupOptions& opt) {
  const QString root = opt.tempDir.isEmpty() ? QDir::tempPath()
                                             : opt.tempDir;
  const qint64 now = opt.nowSec > 0 ? opt.nowSec
                                    : QDateTime::currentSecsSinceEpoch();
  const QFileInfoList entries = QDir(root).entryInfoList(
      QDir::AllEntries | QDir::Hidden | QDir::NoDotAndDotDot |
          QDir::NoSymLinks, QDir::Name);
  int removed = 0;
  for (const QFileInfo& fi : entries) {
    if (!isStaleCandidate(fi, opt, now)) { continue; }
    const bool ok = fi.isDir()
        ? QDir(fi.absoluteFilePath()).removeRecursively()
        : QFile::remove(fi.absoluteFilePath());
    if (ok) { ++removed; }
  }
  return removed;
}

int cleanupStaleTempOnStartup() {
  TempCleanupOptions opt;
  opt.currentPid = QCoreApplication::applicationPid();
  return cleanupStaleTempFiles(opt);
}

}  // namespace toolbox
