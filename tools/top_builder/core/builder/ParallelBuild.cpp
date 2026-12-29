#include "builder/ParallelBuild.h"
#include <QThread>
#include <QThreadPool>
#include "builder/TopAssemble.h"
#include "parser/FolderScan.h"
#include "parser/WorkbookReader.h"

namespace top {
namespace {

// su*.xlsx 한 개를 워커 스레드에서 읽는다. 결과 칸은 파일마다 따로다.
class ReadOneTask : public QRunnable {
 public:
  ReadOneTask(const FoundFile* file, ModuleSource* mod,
              QVector<SourceError>* errs, int* ok, const CancelFlag* cancel)
      : file_(file), mod_(mod), errs_(errs), ok_(ok), cancel_(cancel) {}

  void run() override {
    if (cancelRequested(cancel_)) { return; }
    *ok_ = readModuleWorkbook(*file_, *mod_, *errs_) ? 1 : 0;
  }

 private:
  const FoundFile* file_;
  ModuleSource* mod_;
  QVector<SourceError>* errs_;
  int* ok_;
  const CancelFlag* cancel_;
};

void appendMerged(QVector<ModuleSource>& defs, BuildResult& res,
                  const QVector<ModuleSource>& mods,
                  const QVector<QVector<SourceError>>& errs,
                  const QVector<int>& oks, int count) {
  for (int i = 0; i < count; ++i) {
    for (const SourceError& e : errs.at(i)) { res.errors.append(e); }
    if (oks.at(i) != 0) { defs.append(mods.at(i)); }
  }
}

}  // namespace

BuildResult buildFromFolderParallel(
    const QString& folderPath, const QString& topName,
    const QMap<QString, InstanceOptions>& opts,
    const RowEditMap& edits, const CancelFlag* cancel,
    ParallelReadStats* stats) {
  BuildResult res;
  res.folderPath = folderPath;
  const ScanResult scan = scanFolder(folderPath);
  res.files = scan.files;
  res.errors = scan.errors;
  QVector<const FoundFile*> pending;
  for (const FoundFile& f : scan.files) {
    if (f.recognized) { pending.append(&f); }
  }
  ParallelReadStats st;
  st.fileCount = static_cast<int>(pending.size());
  const int threads = qBound(1, st.fileCount, QThread::idealThreadCount());
  st.threadCount = st.fileCount > 1 ? threads : 1;
  QVector<ModuleSource> mods(st.fileCount);
  QVector<QVector<SourceError>> errs(st.fileCount);
  QVector<int> oks(st.fileCount, 0);
  QThreadPool pool;
  pool.setMaxThreadCount(st.threadCount);
  for (int i = 0; i < st.fileCount; ++i) {
    pool.start(new ReadOneTask(pending.at(i), &mods[i], &errs[i], &oks[i],
                               cancel));
  }
  pool.waitForDone();
  const bool cancelled = cancelRequested(cancel);
  QVector<ModuleSource> defs;
  appendMerged(defs, res, mods, errs, oks, st.fileCount);
  if (cancelled) {
    st.cancelled = true;
  }
  if (stats != nullptr) { *stats = st; }
  if (cancelled) {
    res.ok = false;
    return res;
  }
  return assembleBuild(res, defs, topName, opts, edits);
}

}  // namespace top
