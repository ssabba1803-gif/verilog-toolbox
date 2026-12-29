#include "SlangStageInternal.h"
#ifdef _WIN32
#include <vector>
#include <QCoreApplication>
#include <QDateTime>
#include <QDir>
#include <QFileInfo>
#include <QString>
#include "SlangPath.h"
#include "SlangStageCopy.h"
#include "scan/PathUtil.h"

namespace hv {
namespace slangstage {
namespace {

struct DirEntry {
  QString origQ;
  QString stagedQ;
};

QString utf8Q(const std::string& s) {
  return QString::fromUtf8(s.c_str(), static_cast<int>(s.size()));
}

QString dirFor(std::vector<DirEntry>& dirs, const QString& rootQ,
               const QString& origDir) {
  for (const DirEntry& d : dirs) {
    if (d.origQ.compare(origDir, Qt::CaseInsensitive) == 0) {
      return d.stagedQ;
    }
  }
  const QString q = rootQ + "/d" + QString::number(dirs.size());
  QDir().mkpath(q);
  dirs.push_back(DirEntry{origDir, q});
  return q;
}

}  // namespace

bool needsStage(const SlangInput& in) {
  if (!win::asciiBytes(in.rootDir)) { return true; }
  for (const std::string& f : in.sourceFiles) {
    if (!win::asciiBytes(f)) { return true; }
  }
  for (const std::string& d : in.includeDirs) {
    if (!win::asciiBytes(d)) { return true; }
  }
  return false;
}

bool buildStage(const SlangInput& in, SlangInput& out,
                std::string& stagedRoot) {
  const QString base = win::asciiTempBase();
  if (base.isEmpty()) { return false; }
  const QString rootQ = base + "/vt_hier_" +
      QString::number(QDateTime::currentMSecsSinceEpoch()) + "_" +
      QString::number(QCoreApplication::applicationPid());
  if (!QDir().mkpath(rootQ)) { return false; }
  stagedRoot = win::toPosix(rootQ);
  out.sourceFiles.clear();
  out.includeDirs.clear();
  std::vector<DirEntry> dirs;
  int idx = 0;
  for (const std::string& f : in.sourceFiles) {
    const QString origQ = utf8Q(f);
    const QString dirQ = dirFor(dirs, rootQ, QFileInfo(origQ).absolutePath());
    const QString dstQ = dirQ + "/" + utf8Q(win::sourceName(origQ, idx++));
    const bool copied = win::copyFileTo(origQ, dstQ);
    if (!copied) {
      out.sourceFiles.clear();
      stagedRoot.clear();
      return false;
    }
    registerStagedPath(normalizeAbs(win::toPosix(dstQ)), normalizeAbs(f));
    out.sourceFiles.push_back(win::toPosix(dstQ));
  }
  for (const std::string& d : in.includeDirs) {
    const QString origQ = QFileInfo(utf8Q(d)).absoluteFilePath();
    out.includeDirs.push_back(win::toPosix(dirFor(dirs, rootQ, origQ)));
  }
  for (const DirEntry& d : dirs) {
    win::copyHeaderFiles(d.origQ, d.stagedQ, true);
  }
  return true;
}

void removeStageDir(const std::string& stagedRoot) {
  QDir(utf8Q(stagedRoot)).removeRecursively();
}

}  // namespace slangstage
}  // namespace hv
#endif
