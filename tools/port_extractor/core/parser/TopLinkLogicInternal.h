#pragma once
#ifdef VPE_HAS_SLANG
#include <string>
#include <vector>
#include <slang/ast/Expression.h>
#include <slang/ast/expressions/AssignmentExpressions.h>
#include <slang/ast/statements/MiscStatements.h>
#include <slang/ast/symbols/BlockSymbols.h>
#include <slang/text/SourceManager.h>
#include "../types/TopLinkTypes.h"
#include "TopLinkConnect.h"
#include "TopLinkLogic.h"
#include "TopLinkSlang.h"

namespace vpe {
namespace toplogic {
struct Loc {
  std::string file;
  std::string base;
  bool topFile = true;
  int line = 0;
  int endLine = 0;
};

struct Ctx {
  const slang::SourceManager* sm = nullptr;
  const TopSlangRequest* req = nullptr;
  Db* db = nullptr;
  std::string rootPath;
  bool inBlock = false;
  std::string blockKind;
  std::string blockHead;
  Loc blockLoc;
};

// 한 포트 연결이 로직에서 만난 구동자·읽기(가장 위쪽 줄 하나).
struct Matched {
  const Finding* driver = nullptr;
  const Finding* reader = nullptr;
  bool hasDriver = false;
  bool hasReader = false;
};

std::string relName(const std::string& symPath, const std::string& root);
std::string bitsText(int lo, int hi);
Loc locOf(const slang::SourceManager& sm, const TopSlangRequest& req,
          slang::SourceLocation loc, int endLine = 0);
std::string lineTextAt(const slang::SourceManager& sm,
                       slang::SourceLocation loc);
std::string alwaysHeadOf(const std::string& line);
bool timingHasEdge(const slang::ast::TimingControl* tc);
std::string blockKindOf(const slang::ast::ProceduralBlockSymbol& blk);
void collectTopPorts(const slang::ast::InstanceSymbol& root, Db& db,
                     const std::string& rootPath);
std::string locText(const Finding& f);
std::string locRangeText(const Finding& f);
std::string logicTag(const Finding& f);
std::string driverNote(const Finding& f, const std::string& alias);
std::string readOnlyNote(const Finding& f);
TopCheckInfo checkInfoOf(const Finding& f);

bool underRoot(const std::string& path, const std::string& root);
bool sameFinding(const Finding& a, const Finding& b);
std::string spacedAssign(const std::string& s);
void addAssignExpr(Ctx& c, const slang::ast::AssignmentExpression& a,
                   bool procedural, const Loc& loc, const std::string& kind,
                   const std::string& head);
void pushFinding(Ctx& c, const Finding& f);
using RefList = std::vector<topdetail::NetRef>;
using NetList = std::vector<topdetail::InstanceNets>;
void matchRefs(const Db& db, const RefList& refs, Matched& out);
std::string aliasText(const Finding& f, const NetList& all,
                      const std::string& selfPath);
void addLogicWarnings(const Db& db, const NetList& all,
                      TopSlangOutcome& out);
}  // namespace toplogic
}  // namespace vpe
#endif
