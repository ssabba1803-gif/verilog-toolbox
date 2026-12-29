#pragma once
#include <string>
#include "SlangRun.h"

namespace hv {
namespace slangstage {

void registerStagedPath(const std::string& stagedAbs,
                        const std::string& origAbs);

#ifdef _WIN32
bool needsStage(const SlangInput& in);
bool buildStage(const SlangInput& in, SlangInput& out,
                std::string& stagedRoot);
void removeStageDir(const std::string& stagedRoot);
#else
inline bool needsStage(const SlangInput&) { return false; }
inline bool buildStage(const SlangInput&, SlangInput&, std::string&) {
  return true;
}
inline void removeStageDir(const std::string&) {}
#endif

}  // namespace slangstage
}  // namespace hv
