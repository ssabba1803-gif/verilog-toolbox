#include "io/XlsxPathInternal.h"
#include <string>
#ifdef _WIN32
#include <windows.h>

namespace top {
namespace pathdetail {

bool isAsciiText(const QString& text) {
  for (const QChar c : text) {
    if (c.unicode() > 0x7F) { return false; }
  }
  return true;
}

bool cp949Encodable(const QString& text) {
  const std::wstring w = text.toStdWString();
  BOOL usedDefault = FALSE;
  const int n = WideCharToMultiByte(949, WC_NO_BEST_FIT_CHARS,
      w.data(), static_cast<int>(w.size()), nullptr, 0, nullptr,
      &usedDefault);
  return n > 0 && usedDefault == FALSE;
}

QString shortAsciiPath(const QString& path) {
  const std::wstring w = path.toStdWString();
  wchar_t buf[1024] = {0};
  const DWORD got = GetShortPathNameW(w.c_str(), buf, 1024);
  if (got == 0 || got >= static_cast<DWORD>(1024)) { return QString(); }
  const QString text = QString::fromWCharArray(buf);
  if (!isAsciiText(text)) { return QString(); }
  return text;
}

}  // namespace pathdetail
}  // namespace top
#else
namespace top {
namespace pathdetail {

bool isAsciiText(const QString& text) {
  for (const QChar c : text) {
    if (c.unicode() > 0x7F) { return false; }
  }
  return true;
}

bool cp949Encodable(const QString&) { return true; }

QString shortAsciiPath(const QString&) { return QString(); }

}  // namespace pathdetail
}  // namespace top
#endif
