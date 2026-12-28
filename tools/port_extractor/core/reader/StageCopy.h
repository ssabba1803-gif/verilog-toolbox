#pragma once
#include <map>
#include <string>
#include <vector>
#include "InputStage.h"

#ifdef _WIN32
namespace vpe {
namespace win {
bool asciiBytes(const std::string& s);
bool needsStage(const std::string& primary,
                const std::vector<std::string>& dirs);
std::string srcAsciiName(const std::string& orig, int idx);
std::string lowerAscii(std::string s);
void copyOne(const std::string& orig, const std::string& dst,
             const std::map<std::string, std::string>& texts,
             StageOutput& out);
void copyNested(const std::string& origDir, const std::string& dstDir,
                const std::map<std::string, std::string>& texts,
                StageOutput& out);
void buildStage(const std::string& stageRoot,
                const std::string& primaryOrig,
                const std::string& primaryText,
                const std::vector<std::string>& includeDirs,
                const std::map<std::string, std::string>& headerTexts,
                StageOutput& out);
}  // namespace win
}  // namespace vpe
#endif
