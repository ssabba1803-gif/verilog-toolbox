#include "io/SafeSave.h"
#include <QDir>
#include <QFile>
#include "io/SafeSaveInternal.h"

namespace top {
namespace {
const int kSaveMaxPathChars = 260;
}  // namespace

bool saveTextFileSafely(const QString& finalPath, const QString& content,
                        QString& error) {
  error.clear();
  if (finalPath.isEmpty()) {
    error = "저장할 파일 경로가 비어 있습니다.";
    return false;
  }
  if (finalPath.length() > kSaveMaxPathChars) {
    error = QString("저장 경로가 %1자로 260자를 넘습니다. Windows 경로 길이 "
                    "제한 때문에 저장할 수 없습니다.")
                .arg(finalPath.length());
    return false;
  }
  QString tempDir;
  if (!savedetail::tempDirFor(finalPath, tempDir, error)) { return false; }
  const QString tempPath =
      QDir(tempDir).filePath(savedetail::uniqueTempName());
  QFile out(tempPath);
  if (!out.open(QIODevice::WriteOnly | QIODevice::Truncate)) {
    error = "임시 파일을 만들 수 없습니다: " + out.errorString();
    return false;
  }
  const QByteArray data = content.toUtf8();
  const bool writeOk = out.write(data) == data.size() && out.flush();
  out.close();
  if (!writeOk) {
    QFile::remove(tempPath);
    error = "임시 파일 쓰기에 실패했습니다. 원본 파일은 그대로 유지됩니다.";
    return false;
  }
  if (!savedetail::replaceFile(tempPath, finalPath, error)) {
    QFile::remove(tempPath);
    return false;
  }
  return true;
}

}  // namespace top
