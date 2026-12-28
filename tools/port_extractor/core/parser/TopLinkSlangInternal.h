#pragma once
#include <map>
#include <string>
#include <vector>
#include "TopLinkSlang.h"
#include "../types/TopLinkTypes.h"

#ifdef VPE_HAS_SLANG
#include <slang/ast/Compilation.h>
#include <slang/text/SourceManager.h>

namespace vpe {
namespace topslang {
std::string mapFile(const TopSlangRequest& req, const std::string& f);
bool isTopOrig(const TopSlangRequest& req, const std::string& orig);
void addTopDiags(slang::ast::Compilation& comp,
                 const slang::SourceManager& sm,
                 const TopSlangRequest& req, TopSlangOutcome& out);
// Top 파일 각 최상위 인스턴스 아래 targets 직접 인스턴스의 링크를 모은다.
void collectLinks(
    slang::ast::Compilation& comp,
    const slang::SourceManager& sm, const TopSlangRequest& req,
    std::map<std::string, std::vector<TopInstanceLink>>& byMod);
}  // namespace topslang
}  // namespace vpe
#endif
