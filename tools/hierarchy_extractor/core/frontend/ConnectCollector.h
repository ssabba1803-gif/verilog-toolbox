#pragma once
#include "ConnectInternal.h"
#ifdef HIER_HAS_SLANG
#include <slang/ast/ASTVisitor.h>
#include <slang/ast/symbols/InstanceSymbols.h>
#include <slang/text/SourceManager.h>
#include "../types/ProgressTypes.h"

namespace hv {

// slang AST를 한 번 순회해 인스턴스 포트 연결·넷·assign 별칭을 모은다.
class ConnCollector
    : public slang::ast::ASTVisitor<ConnCollector, true, false> {
 public:
  ConnCollector(const slang::ast::InstanceSymbol& top_,
                const slang::SourceManager& sm_,
                const std::string& rootDir_, RawConn& raw_)
      : top(top_), sm(sm_), rootDir(rootDir_), raw(raw_) {}

  void handle(const slang::ast::InstanceSymbol& inst);
  void handle(const slang::ast::NetSymbol& net);
  void handle(const slang::ast::VariableSymbol& var);
  void handle(const slang::ast::ContinuousAssignSymbol& ca);

  void visitInstance(const slang::ast::InstanceSymbol& inst);
  void addPort(const slang::ast::InstanceSymbol& inst,
               const std::string& instPath, const std::string& modName,
               const slang::ast::PortSymbol& port);
  void addNet(const slang::ast::ValueSymbol& sym, const std::string& kind);
  void addAssign(const slang::ast::ContinuousAssignSymbol& ca);
  bool inModuleScope(const slang::ast::Symbol& sym) const;
  std::string relFile(slang::SourceLocation loc) const;
  void addKey(const std::string& k);
  void addNetRecord(const std::string& path, int width,
                    const std::string& kind, slang::SourceLocation loc);

  const slang::ast::InstanceSymbol& top;
  const slang::SourceManager& sm;
  const std::string& rootDir;
  RawConn& raw;
  const CancelCallback* cancel = nullptr;  // 있으면 인스턴스마다 취소 확인
  bool cancelled = false;
};

}  // namespace hv
#endif
