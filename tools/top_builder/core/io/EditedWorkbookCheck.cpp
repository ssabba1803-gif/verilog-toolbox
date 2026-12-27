#include "io/EditedWorkbookInternal.h"
#include <QDir>
#include <QFileInfo>

namespace top {
namespace editdetail {
namespace {

const int kMaxPathChars = 260;

bool hasWriteBits(const QFileInfo& info) {
  const auto p = info.permissions();
  const auto w = QFileDevice::WriteOwner | QFileDevice::WriteGroup |
                 QFileDevice::WriteOther;
  return (p & w) != 0;
}

bool checkSource(const QString& sourcePath, QString& error) {
  if (sourcePath.isEmpty() || !QFileInfo(sourcePath).isFile()) {
    error = "원본 Excel 파일을 찾을 수 없습니다.";
    return false;
  }
  return true;
}

bool checkTargetFile(const QFileInfo& tgt, QString& error) {
  if (!tgt.exists()) { return true; }
  if (!tgt.isFile()) {
    error = "저장 대상 경로가 파일이 아닙니다: " + tgt.fileName();
    return false;
  }
  if (!tgt.isWritable() || !hasWriteBits(tgt)) {
    error = QString("저장 대상 Excel 파일이 읽기 전용입니다: %1")
                .arg(tgt.fileName());
    return false;
  }
  return true;
}

}  // namespace

bool checkTarget(const QString& sourcePath, const QString& targetPath,
                 QString& error) {
  error.clear();
  if (!checkSource(sourcePath, error)) { return false; }
  if (targetPath.isEmpty()) {
    error = "저장할 Excel 파일 경로가 비어 있습니다.";
    return false;
  }
  if (targetPath.length() > kMaxPathChars) {
    error = QString("저장 경로가 %1자로 260자를 넘습니다. Windows 경로 길이 "
                    "제한 때문에 저장할 수 없습니다.").arg(targetPath.length());
    return false;
  }
  const QFileInfo src(sourcePath);
  const QFileInfo tgt(targetPath);
  const bool inPlace =
      src.absoluteFilePath() == tgt.absoluteFilePath();
  if (inPlace && !hasWriteBits(src)) {
    error = QString("원본 Excel 파일이 읽기 전용입니다: %1")
                .arg(src.fileName());
    return false;
  }
  const QFileInfo di(tgt.absolutePath());
  if (!di.isDir()) {
    error = "저장할 폴더가 없습니다: " + tgt.absolutePath();
    return false;
  }
  if (!di.isWritable() || !hasWriteBits(di)) {
    error = QString("저장 폴더에 쓸 권한이 없습니다: %1").arg(di.fileName());
    return false;
  }
  return checkTargetFile(tgt, error);
}

}  // namespace editdetail
}  // namespace top
