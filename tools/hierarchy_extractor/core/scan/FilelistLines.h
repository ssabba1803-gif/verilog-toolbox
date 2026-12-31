#pragma once
#include <cstddef>
#include <string>
#include <vector>

namespace hv {

std::string stripFilelistComments(const std::string& text);

// 한 줄을 토큰으로 나눈다. 토큰이 maxTokens개를 넘으면 즉시 중단하고
// false를 돌려주며 out에는 maxTokens개까지만 담는다.
bool splitFilelistTokens(const std::string& line, std::size_t maxTokens,
                         std::vector<std::string>& out);

}  // namespace hv
