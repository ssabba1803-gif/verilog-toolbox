#include "Cp949Codec.h"

#ifdef _WIN32
#include <windows.h>
#else
#include <cerrno>
#include <iconv.h>
#endif

namespace vpe {
namespace {
std::string asciiFallback(const std::string& bytes) {
  std::string out;
  out.reserve(bytes.size());
  for (char ch : bytes) {
    unsigned char c = static_cast<unsigned char>(ch);
    if (c < 0x80) { out.push_back(ch); continue; }
    out.push_back('?');
  }
  return out;
}

#ifndef _WIN32
// Linux/macOS: glibc/libiconv의 CP949 → UTF-8 변환. 잘못된 바이트는 '?'로 바꾼다.
std::string iconvToUtf8(const std::string& bytes) {
  iconv_t cd = iconv_open("UTF-8", "CP949");
  if (cd == reinterpret_cast<iconv_t>(-1)) { return asciiFallback(bytes); }
  std::string out;
  out.reserve(bytes.size() * 2);
  char* in = const_cast<char*>(bytes.data());
  size_t inLeft = bytes.size();
  char buf[512];
  while (inLeft > 0) {
    char* outPtr = buf;
    size_t outLeft = sizeof(buf);
    const size_t rc = iconv(cd, &in, &inLeft, &outPtr, &outLeft);
    out.append(buf, sizeof(buf) - outLeft);
    if (rc != static_cast<size_t>(-1)) { continue; }
    if (errno == E2BIG) { continue; }
    out.push_back('?');
    ++in;
    --inLeft;
    iconv(cd, nullptr, nullptr, nullptr, nullptr);
  }
  iconv_close(cd);
  return out;
}
#endif
}  // namespace

#ifdef _WIN32
std::string cp949ToUtf8(const std::string& bytes) {
  if (bytes.empty()) { return {}; }
  int n = static_cast<int>(bytes.size());
  int wideLen = MultiByteToWideChar(949, 0, bytes.data(), n, nullptr, 0);
  if (wideLen <= 0) { return asciiFallback(bytes); }
  std::wstring wide(static_cast<size_t>(wideLen), L'\0');
  MultiByteToWideChar(949, 0, bytes.data(), n, wide.data(), wideLen);
  int utf8Len = WideCharToMultiByte(CP_UTF8, 0, wide.data(), wideLen,
                                    nullptr, 0, nullptr, nullptr);
  if (utf8Len <= 0) { return asciiFallback(bytes); }
  std::string out(static_cast<size_t>(utf8Len), '\0');
  WideCharToMultiByte(CP_UTF8, 0, wide.data(), wideLen, out.data(),
                      utf8Len, nullptr, nullptr);
  return out;
}
#else
std::string cp949ToUtf8(const std::string& bytes) {
  if (bytes.empty()) { return {}; }
  return iconvToUtf8(bytes);
}
#endif
}  // namespace vpe
