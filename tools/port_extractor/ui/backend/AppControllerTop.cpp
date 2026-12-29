#include "VpeAppController.h"
#include <QStringList>
#include <string>
#include <vector>
#include "../../core/parser/AutoTopDetect.h"
#include "../../core/types/TopLinkTypes.h"

namespace {
bool anyInstances(const vpe::ExtractResult& res) {
  for (const vpe::ModuleTopLink& l : res.topLinks) {
    if (!l.instances.empty()) { return true; }
  }
  return false;
}

QStringList toList(const std::vector<std::string>& items) {
  QStringList out;
  for (const std::string& s : items) {
    out << QString::fromStdString(s);
  }
  return out;
}
}  // namespace

void VpeAppController::resetAutoTop() {
  autoTopDone_ = false;
  autoTopTried_ = false;
  autoTopIndex_ = -1;
  autoTopCandidates_.clear();
  top_.path.clear();
}

// 결과를 보고 같은 폴더의 Top 후보를 순서대로 시험한다.
// true를 돌려주면 다음 분석이 시작된 것이므로 이번 결과는 버린다.
bool VpeAppController::advanceAutoTop() {
  if (autoTopTried_ && anyInstances(result_)) {
    autoTopDone_ = true;
    appendLog("Top 자동 감지: " + top_.path);
    return false;
  }
  if (autoTopDone_) { return false; }
  if (autoTopTried_) {
    ++autoTopIndex_;
  } else if (result_.modules.empty() || inputPath_.isEmpty()) {
    autoTopDone_ = true;
    return false;
  } else {
    autoTopCandidates_ = toList(vpe::findAutoTopCandidates(
        inputPath_.toStdString(), result_.modules.front().name));
    autoTopIndex_ = 0;
  }
  if (autoTopIndex_ < autoTopCandidates_.size()) {
    top_.path = autoTopCandidates_.at(autoTopIndex_);
    autoTopTried_ = true;
    recompute();
    return true;
  }
  autoTopDone_ = true;
  if (!autoTopTried_) { return false; }
  // 후보가 모두 실패: Top 없이 한 번 더 분석해 깨끗한 결과를 만든다.
  top_.reset();
  autoTopTried_ = false;
  recompute();
  return true;
}
