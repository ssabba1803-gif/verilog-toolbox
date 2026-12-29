#include "exporter/OutputStage.h"
#include <QDateTime>
#include <QFile>
#include <QFileInfo>
#include <QSet>
#include <QTemporaryDir>
#include "exporter/OutputWriter.h"

namespace apb_demux {
namespace {

bool checkNames(const QVector<QPair<QString, QString>>& items,
                QString& error) {
  QSet<QString> seen;
  for (const auto& it : items) {
    const QString& name = it.first;
    const bool badChar = name.isEmpty() ||
        name.contains(QLatin1Char('/')) || name.contains(QLatin1Char('\\')) ||
        name == QLatin1String(".") || name == QLatin1String("..");
    if (badChar) {
      error = QString("출력 파일 이름이 올바르지 않습니다: '%1'").arg(name);
      return false;
    }
    const QString key = name.toLower();
    if (seen.contains(key)) {
      error = QString("출력 파일 이름이 중복됩니다: %1 "
                      "(Windows는 대소문자를 구분하지 않습니다)").arg(name);
      return false;
    }
    seen.insert(key);
  }
  return true;
}

bool prepareBackup(const QDir& d, QString& bakDir, QString& error) {
  const QString stamp =
      QDateTime::currentDateTime().toString(QStringLiteral("yyyyMMdd_HHmmss"));
  QString name = QStringLiteral(".apbdemux_bak_") + stamp;
  int n = 1;
  while (d.exists(name)) {
    name = QStringLiteral(".apbdemux_bak_") + stamp + "_" +
           QString::number(n++);
  }
  bakDir = d.filePath(name);
  if (!QDir().mkpath(bakDir)) {
    error = QString("백업 폴더를 만들 수 없습니다: %1")
                .arg(QDir::toNativeSeparators(bakDir));
    return false;
  }
  return true;
}

// 백업해 둔 기존 파일을 되돌리고, 새로 옮긴 파일은 지운다.
void rollbackFiles(const QDir& d, const QStringList& placed,
                   const QStringList& moved, const QString& bakDir) {
  for (const QString& n : placed) { QFile::remove(d.filePath(n)); }
  for (const QString& n : moved) {
    QFile::rename(QDir(bakDir).filePath(n), d.filePath(n));
  }
}

bool moveExisting(const QDir& d, const QString& bakDir,
                  const QStringList& existing, QStringList& moved,
                  QString& error) {
  for (const QString& n : existing) {
    if (!QFile::rename(d.filePath(n), QDir(bakDir).filePath(n))) {
      rollbackFiles(d, QStringList(), moved, bakDir);
      error = QString("기존 파일을 백업 폴더로 옮기지 못했습니다: %1")
                  .arg(QDir::toNativeSeparators(d.filePath(n)));
      return false;
    }
    moved << n;
  }
  return true;
}

}  // namespace

bool writeOutputsStaged(const QVector<QPair<QString, QString>>& items,
                        const QDir& d, QStringList& files, QString& error) {
  files.clear();
  if (!checkNames(items, error)) { return false; }
  // 1단계: 같은 폴더의 임시 스테이징 폴더에 전 파일을 마친다.
  QTemporaryDir stage(d.filePath(QStringLiteral(".apbdemux_stage_XXXXXX")));
  if (!stage.isValid()) {
    error = QString("임시 스테이징 폴더를 만들 수 없습니다: %1")
                .arg(QDir::toNativeSeparators(d.path()));
    return false;
  }
  const QDir sd(stage.path());
  for (const auto& it : items) {
    if (!writeTextFile(sd.filePath(it.first), it.second, error)) {
      return false;
    }
  }
  // 2단계: 기존 파일은 타임스탬프 백업 폴더로 옮긴 뒤 교체한다.
  QStringList existing;
  for (const auto& it : items) {
    if (QFileInfo::exists(d.filePath(it.first))) { existing << it.first; }
  }
  const bool hasExisting = !existing.isEmpty();
  QString bakDir;
  QStringList moved;
  if (hasExisting && !prepareBackup(d, bakDir, error)) { return false; }
  if (hasExisting && !moveExisting(d, bakDir, existing, moved, error)) {
    return false;
  }
  QStringList placed;
  for (const auto& it : items) {
    if (!QFile::rename(sd.filePath(it.first), d.filePath(it.first))) {
      rollbackFiles(d, placed, moved, bakDir);
      files.clear();
      error = QString("출력 파일을 최종 위치로 옮기지 못했습니다: %1 "
                      "(기존 파일은 되돌렸습니다)")
                  .arg(QDir::toNativeSeparators(d.filePath(it.first)));
      return false;
    }
    placed << it.first;
    files << it.first;
  }
  return true;
}

}  // namespace apb_demux
