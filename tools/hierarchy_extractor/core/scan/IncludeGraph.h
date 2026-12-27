#pragma once
#include <string>
#include <vector>

namespace hv {

std::vector<std::string> findIncludeNames(const std::string& fileAbs);
std::string resolveIncludePath(const std::string& incName,
                               const std::string& fromFileAbs,
                               const std::vector<std::string>& includeDirs);
std::vector<std::string> collectUsedHeaders(
    const std::vector<std::string>& usedSourceAbs,
    const std::vector<std::string>& includeDirs);

}  // namespace hv
