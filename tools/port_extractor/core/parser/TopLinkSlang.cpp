#include "TopLinkSlang.h"
#include "TopLinkSlangInternal.h"
#include <algorithm>
#include <map>
#include <string>
#include <utility>
#include <vector>
#ifdef VPE_HAS_SLANG
#include <exception>
#include <slang/driver/Driver.h>
#include <slang/util/VersionInfo.h>
namespace vpe {
using namespace slang;
namespace {
void applyRequest(const TopSlangRequest& req, driver::Driver& d) {
  for (const std::string& f : req.opts.utf8Files) {
    d.sourceLoader.addFiles(f);
  }
  for (const std::string& dir : req.opts.includeDirs) {
    d.sourceManager.addUserDirectories(dir);
  }
  for (const auto& kv : req.opts.defines) {
    d.options.defines.push_back(
        kv.second.empty() ? kv.first : kv.first + "=" + kv.second);
  }
}
std::string versionText() {
  using slang::VersionInfo;
  return "slang " + std::to_string(VersionInfo::getMajor()) + "." +
         std::to_string(VersionInfo::getMinor()) + "." +
         std::to_string(VersionInfo::getPatch());
}
void buildLinks(const TopSlangRequest& req,
                std::map<std::string, std::vector<TopInstanceLink>>& byMod,
                TopSlangOutcome& out) {
  for (const std::string& target : req.targets) {
    ModuleTopLink link;
    link.moduleName = target;
    auto it = byMod.find(target);
    if (it != byMod.end()) { link.instances = it->second; }
    std::sort(link.instances.begin(), link.instances.end(),
              [](const TopInstanceLink& a, const TopInstanceLink& b) {
                if (a.line != b.line) { return a.line < b.line; }
                return a.path < b.path;
              });
    out.links.push_back(std::move(link));
  }
}
}  // namespace

TopSlangOutcome collectTopLinks(const TopSlangRequest& req) {
  TopSlangOutcome out;
  out.slangLinked = true;
  out.parserVersion = versionText();
  driver::Driver driver;
  driver.addStandardArgs();
  driver.languageVersion = LanguageVersion::v1800_2017;
  applyRequest(req, driver);
  try {
    if (!driver.parseAllSources()) {
      out.fatalError = "Top 파일과 서브 모듈 소스를 읽지 못했습니다.";
      return out;
    }
    auto comp = driver.createCompilation();
    if (comp == nullptr) {
      out.fatalError = "Verilog 문법 분석을 시작하지 못했습니다.";
      return out;
    }
    const SourceManager& sm = *comp->getSourceManager();
    topslang::addTopDiags(*comp, sm, req, out);
    std::map<std::string, std::vector<TopInstanceLink>> byMod;
    topslang::collectLinks(*comp, sm, req, byMod, out);
    buildLinks(req, byMod, out);
  } catch (const std::exception&) {
    out.fatalError = "Top 파일 분석 중 예상치 못한 오류가 발생했습니다.";
  }
  return out;
}
}  // namespace vpe
#else
namespace vpe {
TopSlangOutcome collectTopLinks(const TopSlangRequest& req) {
  (void)req;
  TopSlangOutcome out;
  out.slangLinked = false;
  out.fatalError = "Verilog 문법 분석 엔진이 포함되지 않은 빌드입니다.";
  return out;
}
}  // namespace vpe
#endif
