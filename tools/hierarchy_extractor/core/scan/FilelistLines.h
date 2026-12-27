#pragma once
#include <string>
#include <vector>

namespace hv {

std::string stripFilelistComments(const std::string& text);
std::vector<std::string> splitFilelistTokens(const std::string& line);

}  // namespace hv
