#pragma once
#include "FolderScanner.h"

namespace hv {
namespace detail {

bool handleInput(const std::string& absPath, const ScanConfig& cfg,
                 ScannedFiles& out, std::string& err);
void walkFolder(const std::string& absDir, const ScanConfig& cfg,
                ScannedFiles& out);
void classifyPath(const std::string& absPath, const ScanConfig& cfg,
                  ScannedFiles& out);
bool handleFilelist(const std::string& absPath, const ScanConfig& cfg,
                    ScannedFiles& out, std::string& err);
void addUniquePath(std::vector<std::string>& v, const std::string& s);
void addIncludeDirFor(ScannedFiles& out, const std::string& fileAbs);

}  // namespace detail
}  // namespace hv
