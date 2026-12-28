#include "TopLinkInternal.h"

#ifdef VPE_HAS_SLANG
#include <string>
#include <slang/ast/expressions/AssignmentExpressions.h>
#include <slang/ast/expressions/ConversionExpression.h>
#include <slang/syntax/AllSyntax.h>
#include <slang/syntax/SyntaxPrinter.h>

namespace vpe {
namespace topdetail {
using namespace slang;
using namespace slang::ast;

namespace {
// 원문 식에서 공백을 한 칸으로 줄이고 앞뒤를 다듬는다.
std::string collapseSpace(const std::string& s) {
  std::string out;
  bool space = false;
  for (char c : s) {
    if (c == ' ' || c == '\t' || c == '\r' || c == '\n') {
      space = true;
      continue;
    }
    if (space && !out.empty()) { out.push_back(' '); }
    space = false;
    out.push_back(c);
  }
  return out;
}

// 연결 식에서 원문 문법 노드를 찾는다(래퍼 안쪽까지 내려간다).
const syntax::ExpressionSyntax* firstSyntax(const Expression& e) {
  if (e.syntax != nullptr) { return e.syntax; }
  if (e.kind == ExpressionKind::Conversion) {
    return firstSyntax(e.as<ConversionExpression>().operand());
  }
  if (e.kind == ExpressionKind::Assignment) {
    return firstSyntax(e.as<AssignmentExpression>().left());
  }
  return nullptr;
}
}  // namespace

const Expression& unwrapConn(const Expression& e0) {
  const Expression* e = &e0;
  for (int i = 0; i < 16; ++i) {
    if (e->kind == ExpressionKind::Conversion) {
      e = &e->as<ConversionExpression>().operand();
      continue;
    }
    if (e->kind == ExpressionKind::Assignment) {
      e = &e->as<AssignmentExpression>().left();
      continue;
    }
    break;
  }
  return *e;
}

std::string connText(const Expression& e) {
  const syntax::ExpressionSyntax* syn = firstSyntax(e);
  if (syn == nullptr) { return ""; }
  syntax::SyntaxPrinter p;
  p.setIncludeTrivia(false);
  p.setIncludeComments(false);
  p.print(*syn);
  return collapseSpace(p.str());
}
}  // namespace topdetail
}  // namespace vpe
#endif
