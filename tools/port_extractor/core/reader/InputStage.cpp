#include "InputStage.h"
#ifdef _WIN32
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#include <filesystem>
#include "../file_guard/PathUtil.h"
#include "StageCopy.h"
#endif

namespace vpe {
StageOutput stageForSlang(const std::string& stageRoot,
    const std::string& primaryOrig, const std::string& primaryText,
    const std::vector<std::string>& includeDirs,
    const std::map<std::string, std::string>& headerTexts) {
  StageOutput out;
  out.srcFile = primaryOrig;
  out.includeDirs = includeDirs;
#ifndef _WIN32
  (void)stageRoot;
  (void)primaryText;
  (void)headerTexts;
#endif
#ifdef _WIN32
  if (!win::needsStage(primaryOrig, includeDirs)) { return out; }
  win::buildStage(stageRoot, primaryOrig, primaryText, includeDirs,
                  headerTexts, out);
#endif
  return out;
}

#ifdef _WIN32
namespace win {
bool asciiBytes(const std::string& s) {
  for (char ch : s) {
    const unsigned char u = static_cast<unsigned char>(ch);
    if (u < 0x20 || u > 0x7E) { return false; }
  }
  return true;
}

bool needsStage(const std::string& primary,
                const std::vector<std::string>& dirs) {
  if (!asciiBytes(primary)) { return true; }
  for (const std::string& d : dirs) {
    if (!asciiBytes(d)) { return true; }
  }
  return false;
}

std::string srcAsciiName(const std::string& orig, int idx) {
  const std::string base = pathToUtf8(pathFromUtf8(orig).filename());
  if (asciiBytes(base)) { return base; }
  return "src" + std::to_string(idx) + ".v";
}
}  // namespace win
#endif

bool asciiPath(const std::string& path) {
#ifdef _WIN32
  return win::asciiBytes(path);
#else
  (void)path;
  return true;
#endif
}

bool anyNonAscii(const std::vector<std::string>& paths) {
  for (const std::string& p : paths) {
    if (!asciiPath(p)) { return true; }
  }
  return false;
}

std::string asciiTempBase(const std::string& fallback) {
#ifdef _WIN32
  if (win::asciiBytes(fallback)) { return fallback; }
  const std::wstring w = pathFromUtf8(fallback).wstring();
  wchar_t buf[1024] = {0};
  const DWORD got = GetShortPathNameW(w.c_str(), buf, 1024);
  if (got == 0 || got >= static_cast<DWORD>(1024)) { return ""; }
  const std::string s = pathToUtf8(std::filesystem::path(buf));
  return win::asciiBytes(s) ? s : "";
#else
  return fallback;
#endif
}
}  // namespace vpe
