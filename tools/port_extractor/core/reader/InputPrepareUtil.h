#pragma once
#include <string>
#include "../types/ExtractConfig.h"

namespace vpe {
struct PreparedInputs;

// 입력 개수·확장자를 확인하고 input에 경로를 돌려준다. 실패하면 진단을 남긴다.
bool validateInputConfig(const ExtractConfig& cfg, PreparedInputs& p,
                         std::string& input);
void writeConvertedInput(PreparedInputs& p, const std::string& input,
                         const std::string& text);
bool ensureTempDir(PreparedInputs& p, const std::string& input,
                   const std::string& tempRoot);
void applyStage(PreparedInputs& p, const std::string& input,
                const std::string& text);
}  // namespace vpe
