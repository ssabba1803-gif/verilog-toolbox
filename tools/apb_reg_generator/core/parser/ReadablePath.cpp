#include "parser/ReadablePath.h"
#include <QFileInfo>
#include "parser/ReadablePathInternal.h"

namespace apb {
namespace {
const int kMaxPathChars = 260;
}  // namespace

bool resolveApbReadablePath(const QString& inputPath, QString& openPath,
                            QString& tempCopy, QString& error) {
  tempCopy.clear();
  openPath.clear();
  error.clear();
  if (inputPath.isEmpty()) {
    error = "파일 경로가 비어 있습니다.";
    return false;
  }
  if (inputPath.length() > kMaxPathChars) {
    error = QString("파일 경로가 %1자로 260자를 넘습니다. Windows 경로 길이 "
                    "제한 때문에 Excel 파일을 열 수 없습니다.")
                .arg(inputPath.length());
    return false;
  }
  const QFileInfo info(inputPath);
  if (!info.exists()) {
    error = "파일을 찾을 수 없습니다: " + inputPath;
    return false;
  }
  if (!info.isFile()) {
    error = "파일이 아닙니다(.xlsx 파일을 선택하세요): " + inputPath;
    return false;
  }
  if (rpdetail::isAsciiText(inputPath)) {
    openPath = inputPath;
    return true;
  }
  return rpdetail::resolveNonAsciiPath(inputPath, openPath, tempCopy, error);
}

}  // namespace apb
