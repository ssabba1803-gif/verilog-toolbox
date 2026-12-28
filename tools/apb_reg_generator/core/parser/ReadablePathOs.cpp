#include "parser/ReadablePathInternal.h"
#include <QCoreApplication>
#include <QDateTime>
#include <QDir>
#include <QFile>
#include <QRandomGenerator>
#ifdef _WIN32
#include <windows.h>
#endif

namespace apb {
namespace rpdetail {
namespace {
[[maybe_unused]] QString uniqueCopyName() {
  const qint64 ms = QDateTime::currentMSecsSinceEpoch();
  const quint32 rnd = QRandomGenerator::global()->generate();
  return QString("apb_read_%1_%2_%3.xlsx")
      .arg(QCoreApplication::applicationPid())
      .arg(ms)
      .arg(rnd, 8, 16, QLatin1Char('0'));
}

#ifdef _WIN32
bool cp949Encodable(const QString& text) {
  const std::wstring w = text.toStdWString();
  BOOL usedDefault = FALSE;
  const int n = WideCharToMultiByte(949, WC_NO_BEST_FIT_CHARS, w.data(),
      static_cast<int>(w.size()), nullptr, 0, nullptr, &usedDefault);
  return n > 0 && usedDefault == FALSE;
}

QString shortAsciiPath(const QString& path) {
  const std::wstring w = path.toStdWString();
  wchar_t buf[1024] = {0};
  const DWORD got = GetShortPathNameW(w.c_str(), buf, 1024);
  if (got == 0 || got >= static_cast<DWORD>(1024)) { return QString(); }
  const QString text = QString::fromWCharArray(buf);
  return isAsciiText(text) ? text : QString();
}
#endif
}  // namespace

bool isAsciiText(const QString& text) {
  for (const QChar c : text) {
    if (c.unicode() > 0x7F) { return false; }
  }
  return true;
}

bool resolveNonAsciiPath(const QString& inputPath, QString& openPath,
                         QString& tempCopy, QString& error) {
#ifdef _WIN32
  const QString shortPath = shortAsciiPath(inputPath);
  if (!shortPath.isEmpty()) {
    openPath = shortPath;
    return true;
  }
  const QString tempDir = QDir::tempPath();
  if (!cp949Encodable(tempDir)) {
    error = QString("임시 폴더 경로('%1')에 CP949로 표현할 수 없는 문자가 "
                    "있어 Excel 파일을 열 수 없습니다.").arg(tempDir);
    return false;
  }
  const QString copy = QDir(tempDir).filePath(uniqueCopyName());
  if (!QFile::copy(inputPath, copy)) {
    error = "한글/비ASCII 경로의 Excel 파일을 임시 폴더로 복사하지 못했습니다: "
        + inputPath;
    return false;
  }
  tempCopy = copy;
  openPath = copy;
  return true;
#else
  // Linux/macOS는 UTF-8 경로를 그대로 연다.
  openPath = inputPath;
  (void)tempCopy;
  (void)error;
  return true;
#endif
}

}  // namespace rpdetail
}  // namespace apb
