#include "backend/StAppController.h"
#include <QDir>
#include <QElapsedTimer>
#include <QFile>
#include <QFileInfo>
#include "tracer/CodeSignalIndex.h"

QVariantMap codeViewMap(const sig::CodeView& view, const QString& rel,
                        double ms, bool fileCut, qint64 bytes);

namespace {
const int kMaxLines = 4000;
const int kMaxCols = 400;
const qint64 kMaxBytes = 512 * 1024;
const int kCacheCap = 8;
}  // namespace

void StAppController::refreshCodeSources() {
  codeFiles_.clear();
  codeRoot_.clear();
  if (hier_ != nullptr && hier_->hasResult()) {
    codeRoot_ = QString::fromStdString(hier_->lastResult().rootDir);
    for (const std::string& f : hier_->lastResult().sourceFiles) {
      codeFiles_ << QString::fromStdString(f);
    }
  }
  codeCache_.clear();
  codeCacheOrder_.clear();
  codeView_.clear();
  emit codeFilesChanged();
  emit codeViewChanged();
}

void StAppController::ensureCodeView() {
  if (codeView_.isEmpty() && !codeFiles_.isEmpty()) { pickCodeFile(0); }
}

void StAppController::pickCodeFile(int index) {
  if (index < 0 || index >= codeFiles_.size()) { return; }
  const QString rel = codeFiles_[index];
  auto hit = codeCache_.find(rel);
  if (hit != codeCache_.end()) {
    codeView_ = hit.value();
    codeView_.insert("cached", true);
    emit codeViewChanged();
    return;
  }
  const QString path = QDir(codeRoot_).filePath(rel);
  QFile f(path);
  if (!f.open(QIODevice::ReadOnly)) { return; }
  const QByteArray raw = f.read(kMaxBytes);
  const bool fileCut = f.size() > raw.size();
  f.close();
  const QString text = QString::fromUtf8(raw);
  std::vector<std::string> names;
  names.reserve(static_cast<size_t>(signalList_.size()));
  for (const QString& s : signalList_) { names.push_back(s.toStdString()); }
  QElapsedTimer t;
  t.start();
  const sig::CodeView view =
      sig::buildCodeView(text.toStdString(), names, kMaxLines, kMaxCols);
  const double ms = static_cast<double>(t.nsecsElapsed()) / 1e6;
  QVariantMap m = codeViewMap(view, rel, ms, fileCut, raw.size());
  codeView_ = m;
  if (codeCacheOrder_.size() >= kCacheCap) {
    codeCache_.remove(codeCacheOrder_.takeFirst());
  }
  QVariantMap stored = m;
  stored.remove("cached");
  codeCache_.insert(rel, stored);
  codeCacheOrder_.append(rel);
  emit codeViewChanged();
}

void StAppController::pickSignal(const QString& name) {
  if (name.trimmed().isEmpty()) { return; }
  trace(name);
}
