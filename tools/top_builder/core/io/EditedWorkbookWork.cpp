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
  if (pathdetail::isAsciiText(dir)) { return dir; }
  const QString shortDir = pathdetail::shortAsciiPath(dir);
  if (!shortDir.isEmpty()) { return shortDir; }
  const QString tempDir = QDir::tempPath();
  if (pathdetail::isAsciiText(tempDir)) { return tempDir; }
  if (pathdetail::cp949Encodable(tempDir)) { return tempDir; }
  return QString();
#else
  return QFileInfo(targetPath).absolutePath();
#endif
}

}  // namespace

bool makeWorkCopy(const QString& sourcePath, const QString& targetPath,
                  QString& workPath, QString& error) {
  workPath.clear();
  const QString dir = workDirFor(targetPath);
  if (dir.isEmpty()) {
    error = "임시 작업 폴더를 정하지 못했습니다. 경로에 쓸 수 없는 문자가 "
            "있습니다.";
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

bool makeBackup(const QString& targetPath, QString& backupPath,
                QString& error) {
  backupPath.clear();
  if (!QFileInfo::exists(targetPath)) { return true; }
  const QString bak = targetPath + ".bak";
  if (QFileInfo::exists(bak) && !QFile::remove(bak)) {
    error = "이전 백업 파일(.bak)을 지우지 못했습니다. "
            "Excel에서 백업 파일을 열고 있지 않은지 확인하세요.";
    return false;
  }
  if (!QFile::copy(targetPath, bak)) {
    error = "원본 Excel의 백업 파일(.bak)을 만들지 못했습니다. "
            "폴더 권한과 디스크 공간을 확인하세요.";
    return false;
  }
  backupPath = bak;
  return true;
}

}  // namespace editdetail
}  // namespace top
