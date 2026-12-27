#pragma once
#include <filesystem>
#include <string>
#include <vector>

namespace hv {

namespace fs = std::filesystem;

// UTF-8 std::string <-> std::filesystem::path (Windows는 u8string 경로 사용).
fs::path pathFromUtf8(const std::string& utf8);
std::string pathToUtf8(const fs::path& p);

std::string slashPath(const std::string& p);
std::string normalizeAbs(const fs::path& p);
std::string normalizeAbs(const std::string& utf8Path);

std::string makeRelative(const std::string& absPath,
                         const std::string& rootAbs);
std::string lowerText(const std::string& s);
bool isSourceExt(const std::string& utf8Path);
bool isHeaderExt(const std::string& utf8Path);
bool isFilelistExt(const std::string& utf8Path);
std::string trimText(const std::string& s);
std::string joinCsv(const std::vector<std::string>& items);
uint64_t fileSizeBytes(const std::string& utf8Path);
std::string fileMtimeText(const std::string& utf8Path);

}  // namespace hv
