#pragma once
#include <map>
#include <string>
#include <vector>
#include "TopLinkSlang.h"
#include "TopLinkConcat.h"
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
// 연접 분해 결과와 Top 로직 경고도 outcome에 담는다.
void collectLinks(
    slang::ast::Compilation& comp,
    const slang::SourceManager& sm, const TopSlangRequest& req,
    std::map<std::string, std::vector<TopInstanceLink>>& byMod,
    TopSlangOutcome& out);
// 한 인스턴스의 concat 포트를 연접 분해 시트 항목으로 나눈다.
void applyConcatPorts(TopInstanceLink& link,
                      const slang::ast::InstanceSymbol& inst,
                      const topconcat::DeclMap& decls,
                      const TopSlangRequest& req, TopSlangOutcome& out);
}  // namespace topslang
}  // namespace vpe
#endif
