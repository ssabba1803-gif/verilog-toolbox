#pragma once
#ifdef VPE_HAS_SLANG
#include <map>
#include <string>
#include <vector>
#include "FolderTopInternal.h"
#include "../reader/InputPreparer.h"
#include <slang/ast/ASTVisitor.h>
#include <slang/ast/Compilation.h>
#include <slang/ast/symbols/BlockSymbols.h>
#include <slang/ast/symbols/InstanceSymbols.h>
#include <slang/text/SourceManager.h>

namespace vpe {
namespace ftop {
// 폴더 파일들을 UTF-8로 준비해 모은다(임시 폴더는 소멸 시 정리).
struct PrepSet {
  std::vector<PreparedInputs> parts;
  std::vector<std::string> utf8;
  std::vector<std::string> dirs;
  std::map<std::string, std::string> origOf;  // slang 경로 -> 원본 경로
  ~PrepSet();
  void add(const std::string& f, const ExtractConfig& base,
           const std::string& tempBase);
};

// 컴파일에서 모든 모듈의 포트 목록을 모은다(추가 파싱 없음).
void collectFolderModules(slang::ast::Compilation& comp,
                          const slang::SourceManager& sm, const PrepSet& set,
                          std::vector<RawModule>& out);

// slang 소스 위치의 파일 경로를 원본 경로로 되돌린다.
std::string origOfSlang(const PrepSet& set, const slang::SourceManager& sm,
                        slang::SourceLocation loc);
// 루트 기준 인스턴스 상대 경로(예: g_ch[0].u_rep).
std::string relPath(const std::string& full, const std::string& root);

// 최상위 인스턴스 아래 직계 자식만 모으는 방문자.
struct ChildScan : slang::ast::ASTVisitor<ChildScan, false, false> {
  const slang::ast::InstanceSymbol& root;
  std::string rootPath;
  std::vector<const slang::ast::InstanceSymbol*> children;
  explicit ChildScan(const slang::ast::InstanceSymbol& r);
  void handle(const slang::ast::InstanceSymbol& inst);
  void handle(const slang::ast::GenerateBlockSymbol& b);
  void handle(const slang::ast::GenerateBlockArraySymbol& a);
  void handle(const slang::ast::InstanceArraySymbol& a);
};
}  // namespace ftop
}  // namespace vpe
#endif
