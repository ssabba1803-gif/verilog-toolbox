#include "ExcelWriter.h"
#include "ExcelPathGuard.h"

#ifdef VPE_HAS_XLSXWRITER
#include <algorithm>
#include <filesystem>
#include "ExcelSheets.h"
#include "SheetNames.h"
#ifdef _WIN32
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#include <cstring>
#include "../file_guard/FileGuard.h"
#include "../file_guard/PathUtil.h"
#include "../file_guard/TimeStamp.h"
#endif

namespace vpe {
namespace {
std::string cellErrorText(int code) {
  if (code == LXW_ERROR_MAX_STRING_LENGTH_EXCEEDED) {
    return "Excel 셀 문자열이 Excel 한도(32,767자)를 넘어 저장할 수 "
           "없습니다. 포트 이름·주석을 줄인 뒤 다시 시도하세요.";
  }
  return "Excel 셀 저장 실패(코드 " + std::to_string(code) + ")";
}
#ifdef _WIN32
bool isAsciiPath(const std::string& s) {
  return std::all_of(s.begin(), s.end(), [](char c) {
    return static_cast<unsigned char>(c) < 0x80;
  });
}

// 폴더의 8.3 ASCII 짧은 경로(없거나 ASCII가 아니면 빈 문자열).
std::string shortAsciiDir(const std::filesystem::path& dir) {
  constexpr DWORD kBuf = 1024;
  wchar_t buf[kBuf] = {0};
  const DWORD n = GetShortPathNameW(dir.wstring().c_str(), buf, kBuf);
  if (n == 0 || n >= kBuf) { return std::string(); }
  const std::string s = pathToUtf8(std::filesystem::path(buf));
  return isAsciiPath(s) ? s : std::string();
}

bool sameVolume(const std::filesystem::path& a,
                const std::filesystem::path& b) {
  constexpr DWORD kBuf = 1024;
  wchar_t va[kBuf] = {0};
  wchar_t vb[kBuf] = {0};
  if (GetVolumePathNameW(a.wstring().c_str(), va, kBuf) == 0) {
    return false;
  }
  if (GetVolumePathNameW(b.wstring().c_str(), vb, kBuf) == 0) {
    return false;
  }
  return _wcsicmp(va, vb) == 0;
}

// libxlsxwriter는 Windows에서 UTF-8 경로를 받는다(ANSI path.string()은 한글에서 깨짐).
// 최종 파일과 같은 폴더·같은 볼륨의 ASCII 경로에만 쓴다(다른 볼륨 복사식 이동 금지).
// 쓸 수 있는 경로가 없으면 빈 문자열.
std::string asciiTempPath(const std::string& finalPath) {
  namespace fs = std::filesystem;
  const fs::path dir = pathFromUtf8(finalPath).parent_path();
  const std::string dirU8 = pathToUtf8(dir);
  if (isAsciiPath(dirU8)) {
    return pathToUtf8(dir / uniqueTempName(".xlsx"));
  }
  const std::string shortDir = shortAsciiDir(dir);
  if (!shortDir.empty()) {
    return pathToUtf8(pathFromUtf8(shortDir) / uniqueTempName(".xlsx"));
  }
  std::error_code ec;
  const fs::path temp = fs::temp_directory_path(ec);
  std::string t = ec ? std::string() : pathToUtf8(temp);
  if (!t.empty() && !isAsciiPath(t)) { t = shortAsciiDir(temp); }
  if (!t.empty() && isAsciiPath(t) && sameVolume(dir, temp)) {
    return pathToUtf8(pathFromUtf8(t) / uniqueTempName(".xlsx"));
  }
  return std::string();
}
#endif
}  // namespace

bool writeExcelWorkbook(const std::string& path, const ExcelBook& book,
                        std::string& error) {
#ifdef _WIN32
  const std::string writePath = asciiTempPath(path);
  if (writePath.empty()) {
    error = "저장 폴더('" + path + "')와 같은 볼륨에 ASCII 임시 경로를 만들 수 "
            "없어 저장할 수 없습니다. 폴더 경로를 영문으로 바꾸세요.";
    return false;
  }
#else
  const std::string writePath = path;
#endif
  if (!excelWritePathOk(path, writePath, error)) { return false; }
  lxw_workbook_options opts{};
  // libxlsxwriter 1.2.2: strings_to_* 옵션 없음, write_string은 수식 해석 안 함.
  lxw_workbook* wb = workbook_new_opt(writePath.c_str(), &opts);
  if (wb == nullptr) {
    error = "Excel 파일을 만들 수 없음: " + path;
#ifdef _WIN32
    removeFile(writePath);
#endif
    return false;
  }
  std::vector<std::string> mods;
  for (const ModuleInfo& m : book.modules) { mods.push_back(m.name); }
  std::vector<std::string> names = makePortsSheetNames(mods);
  lxw_error err = LXW_NO_ERROR;
  for (size_t i = 0; i < book.modules.size(); ++i) {
    err = writePortsSheet(wb, names[i], book.modules[i]);
    if (err != LXW_NO_ERROR) { break; }
  }
  if (err == LXW_NO_ERROR) { err = writeConcatSheet(wb, book); }
  if (err == LXW_NO_ERROR) { err = writeDetailsSheet(wb, book); }
  if (err == LXW_NO_ERROR) { err = writeReportSheet(wb, book); }
  if (err == LXW_NO_ERROR) { err = writeChangesSheet(wb, book); }
  lxw_error closeErr = workbook_close(wb);
  if (err != LXW_NO_ERROR || closeErr != LXW_NO_ERROR) {
    int code = static_cast<int>(err != LXW_NO_ERROR ? err : closeErr);
    error = cellErrorText(code) + ": " + path;
#ifdef _WIN32
    removeFile(writePath);
#endif
    return false;
  }
#ifdef _WIN32
  if (!moveReplace(writePath, path, error)) {
    removeFile(writePath);
    return false;
  }
#endif
  return true;
}
}  // namespace vpe
#else
namespace vpe {
bool writeExcelWorkbook(const std::string& path, const ExcelBook& book,
                        std::string& error) {
  if (!excelWritePathOk(path, path, error)) { return false; }
  (void)book;
  error = "libxlsxwriter가 연결되지 않았습니다";
  return false;
}
}  // namespace vpe
#endif
