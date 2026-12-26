#pragma once
#include <filesystem>
#include <string>

namespace vpe {
std::filesystem::path pathFromUtf8(const std::string& utf8);
std::string pathToUtf8(const std::filesystem::path& p);
// 같은 파일을 가리키는 다른 표기를 하나로 맞춘 비교용 키(절대·정규화·구분자/대소문자).
std::string pathKey(const std::string& utf8);
}  // namespace vpe
