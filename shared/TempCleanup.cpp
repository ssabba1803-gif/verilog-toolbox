#include "TempCleanup.h"
#include <QCoreApplication>
#include <QDateTime>
#include <QDir>
#include <QFile>
#include <QFileInfo>
#include <QFileInfoList>
#ifdef _WIN32
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#else
#include <cerrno>
#include <csignal>
#include <limits>
#include <unistd.h>
#endif
#include "TempCleanupMatch.h"

namespace toolbox {
namespace {
using namespace tempcleanup;

// 공용 작업 폴더(verilog-port-extractor) 안에 살아 있는 프로세스의 작업
// 폴더가 하나라도 있으면 그 묶음은 지우지 않는다.
bool sharedDirHasLive(const QString& dirPath, qint64 currentPid) {
  const QFileInfoList kids = QDir(dirPath).entryInfoList(
      QDir::Dirs | QDir::NoDotAndDotDot | QDir::NoSymLinks, QDir::Name);
  for (const QFileInfo& k : kids) {
    qint64 pid = -1;
    if (!workDirPid(k.fileName(), &pid)) { continue; }
    if (pid == currentPid || isProcessAlive(pid)) { return true; }
  }
  return false;
}

// 다른 인스턴스(타 PID)가 아직 살아 있으면 24시간이 지나도 그 폴더를
// 지우면 안 된다.
bool pidDirIsStale(qint64 pid, const TempCleanupOptions& opt) {
  if (pid == opt.currentPid) { return false; }
  return !isProcessAlive(pid);
}

bool isOldTempDir(const QFileInfo& fi, const TempCleanupOptions& opt) {
  const QString name = fi.fileName();
  qint64 pid = -1;
  if (tempDirPid(name, &pid)) { return pidDirIsStale(pid, opt); }
  if (!isSharedWorkDir(name)) { return false; }
  return !sharedDirHasLive(fi.absoluteFilePath(), opt.currentPid);
}

bool isStaleCandidate(const QFileInfo& fi, const TempCleanupOptions& opt,
                      qint64 now) {
  const bool candidate = fi.isDir()
      ? isOldTempDir(fi, opt)
      : isTempFileName(fi.fileName());
  if (!candidate) { return false; }
  return now - fi.lastModified().toSecsSinceEpoch() >= opt.maxAgeSec;
}

}  // namespace

bool isProcessAlive(qint64 pid) {
  if (pid <= 0) { return false; }
#ifdef _WIN32
  if (pid > static_cast<qint64>(MAXDWORD)) { return false; }
  HANDLE h = OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE,
                         static_cast<DWORD>(pid));
  // 접근이 거부되면 존재하지만 권한이 없는 살아 있는 프로세스다.
  if (h == nullptr) { return GetLastError() == ERROR_ACCESS_DENIED; }
  DWORD code = 0;
  const BOOL ok = GetExitCodeProcess(h, &code);
  CloseHandle(h);
  return ok != FALSE && code == STILL_ACTIVE;
#else
  if (pid > static_cast<qint64>(std::numeric_limits<pid_t>::max())) {
    return false;
  }
  errno = 0;
  if (::kill(static_cast<pid_t>(pid), 0) == 0) { return true; }
  // EPERM은 프로세스가 있지만 신호를 보낼 권한만 없는 경우다.
  return errno == EPERM;
#endif
}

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
