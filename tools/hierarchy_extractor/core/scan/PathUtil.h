#pragma once
#include <cstdint>
#include <filesystem>
#include <string>
#include <vector>

namespace hv {
namespace fs = std::filesystem;

std::string slashPath(const std::string& p);
std::string normalizeAbs(const fs::path& p);
std::string makeRelative(const std::string& absPath,
                         const std::string& rootAbs);
bool isSourceExt(const fs::path& p);
bool isHeaderExt(const fs::path& p);
bool isFilelistExt(const fs::path& p);
std::string lowerText(const std::string& s);
std::string trimText(const std::string& s);
std::string joinCsv(const std::vector<std::string>& items);
uint64_t fileSizeBytes(const std::string& p);
std::string fileMtimeText(const std::string& p);

}  // namespace hv
