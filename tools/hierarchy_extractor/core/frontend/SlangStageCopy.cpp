#include "SlangStageCopy.h"
#ifdef _WIN32
#include <QDir>
#include <QDirIterator>
#include <QFile>
#include <QFileInfo>
#include <windows.h>
#include "SlangStageInternal.h"
#include "scan/PathUtil.h"

namespace hv {
namespace slangstage {
namespace win {

bool asciiBytes(const std::string& s) {
  for (const char c : s) {
    const unsigned char u = static_cast<unsigned char>(c);
    if (u < 0x20 || u > 0x7E) { return false; }
  }
  return true;
}

std::string toPosix(const QString& q) {
  return QDir::fromNativeSeparators(q).toStdString();
}

QString asciiTempBase() {
  const QString tmp = QDir::tempPath();
  if (asciiBytes(toPosix(tmp))) { return tmp; }
  const std::wstring w = tmp.toStdWString();
  wchar_t buf[1024] = {0};
  const DWORD got = GetShortPathNameW(w.c_str(), buf, 1024);
  if (got == 0 || got >= static_cast<DWORD>(1024)) { return QString(); }
  const QString s = QString::fromWCharArray(buf);
  if (!asciiBytes(toPosix(s))) { return QString(); }
  return s;
}

bool copyFileTo(const QString& from, const QString& to) {
  QDir().mkpath(QFileInfo(to).absolutePath());
  if (QFile::exists(to) && !QFile::remove(to)) { return false; }
  return QFile::copy(from, to);
}

void copyHeaderFiles(const QString& origDir, const QString& stagedDir,
                     bool recursive) {
  const QDirIterator::IteratorFlags flags =
      recursive ? QDirIterator::Subdirectories
                : QDirIterator::NoIteratorFlags;
  const QDir base(origDir);
  QDirIterator it(origDir, QDir::Files, flags);
  while (it.hasNext()) {
    const QString f = it.next();
    const QString low = QFileInfo(f).fileName().toLower();
    const bool header = low.endsWith(".vh") || low.endsWith(".svh");
    const QString rel = base.relativeFilePath(f);
    if (!header || !asciiBytes(toPosix(rel))) { continue; }
    const QString dst = stagedDir + "/" + rel;
    const bool ok = copyFileTo(f, dst);
    if (!ok) { continue; }
    registerStagedPath(normalizeAbs(toPosix(dst)),
                       normalizeAbs(toPosix(f)));
  }
}

std::string sourceName(const QString& origQ, int idx) {
  const QString base = QFileInfo(origQ).fileName();
  if (asciiBytes(toPosix(base))) { return toPosix(base); }
  return "f" + std::to_string(idx) + ".v";
}

}  // namespace win
}  // namespace slangstage
}  // namespace hv
#endif
