#include "SlangPath.h"
#include <map>
#include <mutex>
#include "SlangStageInternal.h"

namespace hv {
namespace slangstage {
namespace {

std::mutex gMu;
std::map<std::string, std::string> gMap;

}  // namespace

void registerStagedPath(const std::string& stagedAbs,
                        const std::string& origAbs) {
  std::lock_guard<std::mutex> lk(gMu);
  gMap[stagedAbs] = origAbs;
}

bool lookupStagedPath(const std::string& stagedAbs, std::string& origAbs) {
  std::lock_guard<std::mutex> lk(gMu);
  const auto it = gMap.find(stagedAbs);
  if (it == gMap.end()) { return false; }
  origAbs = it->second;
  return true;
}

bool hasStagedPaths() {
  std::lock_guard<std::mutex> lk(gMu);
  return !gMap.empty();
}

void clearStagedPaths() {
  std::lock_guard<std::mutex> lk(gMu);
  gMap.clear();
}

Stage::Stage(Stage&& o) noexcept
    : input(std::move(o.input)), stagedRoot(std::move(o.stagedRoot)) {
  o.stagedRoot.clear();
}

Stage& Stage::operator=(Stage&& o) noexcept {
  input = std::move(o.input);
  stagedRoot = std::move(o.stagedRoot);
  o.stagedRoot.clear();
  return *this;
}

Stage::~Stage() {
  if (stagedRoot.empty()) { return; }
  removeStageDir(stagedRoot);
  clearStagedPaths();
}

Stage stageForSlang(const SlangInput& in) {
  Stage st;
  st.input = in;
#ifdef _WIN32
  if (needsStage(in)) { buildStage(in, st.input, st.stagedRoot); }
#endif
  return st;
}

}  // namespace slangstage
}  // namespace hv
