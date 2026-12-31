#include "io/EditedWorkbookInternal.h"
#include <QCoreApplication>
#include <QDateTime>
#include <QDir>
#include <QFile>
#include <QFileInfo>
#include <QRandomGenerator>
#include "io/XlsxPathInternal.h"

namespace top {
namespace editdetail {
namespace {

QString uniqueEditName() {
  const qint64 ms = QDateTime::currentMSecsSinceEpoch();
  const quint32 rnd = QRandomGenerator::global()->generate();
  return QString("top_edit_%1_%2_%3.xlsx")
      .arg(QCoreApplication::applicationPid())
      .arg(ms)
      .arg(rnd, 8, 16, QLatin1Char('0'));
}

QString workDirFor(const QString& targetPath) {
#ifdef _WIN32
  const QString dir = QFileInfo(targetPath).absolutePath();
  const QString shortDir = pathdetail::shortAsciiPath(dir);
  const QString tempDir = QDir::tempPath();
  const bool tempUsable = pathdetail::isAsciiText(tempDir) ||
                          pathdetail::cp949Encodable(tempDir);
  // 다른 볼륨의 임시 폴더에 사본을 만들면 원자적 교체가 불가능하다.
  const bool sameVol = pathdetail::sameVolume(dir, tempDir);
  return chooseWorkDir(pathdetail::isAsciiText(dir), dir, shortDir, tempDir,
                       tempUsable, sameVol);
#else
  return QFileInfo(targetPath).absolutePath();
#endif
}

}  // namespace

QString chooseWorkDir(bool dirAscii, const QString& dir,
                      const QString& shortDir, const QString& tempDir,
                      bool tempUsable, bool tempSameVol) {
  if (dirAscii) { return dir; }
  if (!shortDir.isEmpty()) { return shortDir; }
  if (tempUsable && tempSameVol) { return tempDir; }
  return QString();
}

bool makeWorkCopy(const QString& sourcePath, const QString& targetPath,
                  QString& workPath, QString& error) {
  workPath.clear();
  const QString dir = workDirFor(targetPath);
  if (dir.isEmpty()) {
    error = "저장 폴더와 같은 볼륨에 ASCII 임시 경로를 만들 수 없어 저장할 "
            "수 없습니다. 저장 폴더 경로를 영문으로 바꾸세요.";
    return false;
  }
  const QString path = QDir(dir).filePath(uniqueEditName());
  if (!QFile::copy(sourcePath, path)) {
    error = "원본 Excel을 임시 작업 파일로 복사하지 못했습니다. "
            "폴더 권한과 남은 디스크 공간을 확인하세요.";
    return false;
  }
  workPath = path;
  return true;
}

bool copyViaTemp(const QString& sourcePath, const QString& destPath,
                 QString& error) {
  const QString tmpPath = destPath + QStringLiteral(".tmp_") +
      QString::number(QCoreApplication::applicationPid()) + "_" +
      QString::number(QDateTime::currentMSecsSinceEpoch());
  if (!QFile::copy(sourcePath, tmpPath)) {
    error = "원본 Excel 백업 파일을 만들지 못했습니다. "
            "폴더 권한과 디스크 공간을 확인하세요.";
    return false;
  }
#ifdef _WIN32
  QFile::remove(destPath);
#endif
  if (!QFile::rename(tmpPath, destPath)) {
    QFile::remove(tmpPath);
    error = "백업 파일을 최종 이름으로 바꾸지 못했습니다. "
            "Excel에서 백업 파일을 열고 있지 않은지 확인하세요.";
    return false;
  }
  return true;
}

QString uniqueBackupName(const QString& targetPath) {
  const QString stamp =
      QDateTime::currentDateTime().toString(QStringLiteral("yyyyMMdd_HHmmss"));
  QString path = targetPath + ".bak_" + stamp;
  int n = 1;
  while (QFileInfo::exists(path)) {
    path = targetPath + ".bak_" + stamp + "_" + QString::number(n++);
  }
  return path;
}

bool makeBackup(const QString& targetPath, QString& backupPath,
                QString& error) {
  backupPath.clear();
  if (!QFileInfo::exists(targetPath)) { return true; }
  const QString bak = targetPath + ".bak";
  // 최초 원본 .bak은 지우지 않는다. 이미 있으면 시각이 붙은 백업을 추가한다.
  const QString dest = QFileInfo::exists(bak) ? uniqueBackupName(targetPath)
                                              : bak;
  if (!copyViaTemp(targetPath, dest, error)) { return false; }
  backupPath = dest;
  return true;
}

}  // namespace editdetail
}  // namespace top
