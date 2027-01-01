#include "io/XlsxPath.h"
#include <QCoreApplication>
#include <QDateTime>
#include <QDir>
#include <QFile>
#include <QFileInfo>
#include <QRandomGenerator>
#include "io/XlsxPathInternal.h"

namespace top {
namespace {
const int kMaxPathChars = 260;

[[maybe_unused]] QString uniqueCopyName() {
  const qint64 ms = QDateTime::currentMSecsSinceEpoch();
  const quint32 rnd = QRandomGenerator::global()->generate();
  return QString("top_builder_%1_%2_%3.xlsx")
      .arg(QCoreApplication::applicationPid())
      .arg(ms)
      .arg(rnd, 8, 16, QLatin1Char('0'));
}
}  // namespace

bool checkInputPath(const QString& inputPath, QString& error) {
  if (inputPath.isEmpty()) {
    error = "파일 경로가 비어 있습니다.";
    return false;
  }
  if (inputPath.length() > kMaxPathChars) {
    error = QString("파일 경로가 %1자로 260자를 넘습니다. Windows 경로 길이 "
                    "제한으로 Excel 파일을 열 수 없습니다.")
                .arg(inputPath.length());
    return false;
  }
  const QFileInfo info(inputPath);
  if (!info.exists()) {
    error = "파일을 찾을 수 없습니다: " + inputPath;
    return false;
  }
  if (!info.isFile()) {
    error = "파일이 아닙니다: " + inputPath;
    return false;
  }
  return true;
}

bool resolveReadablePath(const QString& inputPath, QString& openPath,
                         QString& tempCopy, QString& error) {
  tempCopy.clear();
  openPath.clear();
  if (!checkInputPath(inputPath, error)) { return false; }
  if (pathdetail::isAsciiText(inputPath)) {
    openPath = inputPath;
    return true;
  }
#ifdef _WIN32
  const QString shortPath = pathdetail::shortAsciiPath(inputPath);
  if (!shortPath.isEmpty()) { openPath = shortPath; return true; }
  const QString tempDir = QDir::tempPath();
  if (!pathdetail::cp949Encodable(tempDir)) {
    error = QString("임시 폴더 경로('%1')에 CP949로 표현할 수 없는 문자가 "
                    "있어 Excel 파일을 열 수 없습니다.").arg(tempDir);
    return false;
  }
  const QString copy = QDir(tempDir).filePath(uniqueCopyName());
  if (!QFile::copy(inputPath, copy)) {
    error = "비ASCII 경로의 Excel 파일을 임시 폴더로 복사하지 못했습니다: "
        + inputPath;
    return false;
  }
  tempCopy = copy;
  openPath = copy;
  return true;
#else
  openPath = inputPath;
  return true;
#endif
}

namespace pathdetail {
QString pickAsciiBase(const QString& tempPath, const QString& shortPath) {
  if (tempPath.isEmpty()) { return QString(); }
  if (isAsciiText(tempPath)) { return tempPath; }
  if (shortPath.isEmpty()) { return QString(); }
  return isAsciiText(shortPath) ? shortPath : QString();
}

QString asciiTempBase() {
#ifdef _WIN32
  const QString tmp = QDir::tempPath();
  return pickAsciiBase(tmp, shortAsciiPath(tmp));
#else
  return QDir::tempPath();
#endif
}

QString tempDirTemplate(const QString& name) {
  QString base = asciiTempBase();
  if (base.isEmpty()) { base = QDir::tempPath(); }
  while (base.endsWith(QLatin1Char('/')) || base.endsWith(QLatin1Char('\\'))) {
    base.chop(1);
  }
  return base + "/vt_" + name + "_XXXXXX";
}
}  // namespace pathdetail

}  // namespace top
