#pragma once
#include <filesystem>
#include <string>
#include "FilelistParser.h"

namespace hv {
namespace detail {

std::string filelistResolveFrom(const std::filesystem::path& base,
                                const std::string& p);
void filelistAddDefineText(const std::string& text, FilelistData& out);
void filelistAddDefineList(const std::string& rest, FilelistData& out);
void filelistAddIncdirs(const std::string& rest,
                        const std::filesystem::path& base,
                        FilelistData& out);
bool filelistFail(std::string& err, const std::string& msg);

}  // namespace detail
}  // namespace hv
