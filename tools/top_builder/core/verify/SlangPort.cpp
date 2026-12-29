#include "verify/SlangShared.h"
#ifdef TOP_VERIFY_HAS_SLANG
#include <string>
#include <slang/ast/Expression.h>
#include <slang/ast/SemanticFacts.h>
#include <slang/ast/expressions/AssignmentExpressions.h>
#include <slang/ast/expressions/ConversionExpression.h>
#include <slang/ast/symbols/PortSymbols.h>
#include <slang/ast/types/Type.h>
#include <slang/text/SourceManager.h>
namespace top::verify::slangdetail {
namespace portdetail {
using namespace slang;
using namespace slang::ast;
QString dirText(ArgumentDirection d) {
  if (d == ArgumentDirection::In) { return QStringLiteral("input"); }
  if (d == ArgumentDirection::Out) { return QStringLiteral("output"); }
  return QStringLiteral("inout");
}
bool stepConversion(const Expression*& cur, bool& mismatch) {
  const auto& c = cur->as<ConversionExpression>();
  if (!c.isImplicit()) { return false; }
  const Expression& op = c.operand();
  const int ow = static_cast<int>(op.type->getBitWidth());
  const int cw = static_cast<int>(cur->type->getBitWidth());
  if (ow != cw) { mismatch = true; }
  cur = &op;
  return true;
}
bool stepAssignment(const Expression*& cur) {
  const auto& a = cur->as<AssignmentExpression>();
  if (!a.isLValueArg()) { return false; }
  cur = &a.left();
  return true;
}
// 최상위 암시 변환/포트 lvalue 래퍼를 벗긴다. 폭이 바뀌는 암시 변환을
// 만나면 mismatch=true(연결 식 폭 ≠ 포트 폭).
const Expression* unwrapConn(const Expression& e, bool& mismatch) {
  const Expression* cur = &e;
  mismatch = false;
  for (int guard = 0; guard < 8; ++guard) {
    const ExpressionKind k = cur->kind;
    if (k == ExpressionKind::Conversion && stepConversion(cur, mismatch)) {
      continue;
    }
    if (k == ExpressionKind::Assignment && stepAssignment(cur)) {
      continue;
    }
    return cur;
  }
  return cur;
}
}  // namespace portdetail
void collectPort(const slang::ast::PortSymbol& port,
                 const slang::ast::PortConnection* pc,
                 const slang::SourceManager& sm, const QString& rootPath,
                 const AssignMaps& maps, ActualPort& out) {
  using namespace slang::ast;
  out.name = QString::fromStdString(std::string(port.name));
  out.dir = portdetail::dirText(port.direction);
  out.width = static_cast<int>(port.getType().getBitWidth());
  const Expression* raw = pc != nullptr ? pc->getExpression() : nullptr;
  if (raw == nullptr) { return; }
  bool mismatch = false;
  const Expression* cur = portdetail::unwrapConn(*raw, mismatch);
  out.exprMismatch = mismatch;
  out.line = static_cast<int>(sm.getLineNumber(raw->sourceRange.start()));
  QVector<ConnBit> msbFirst;
  if (!expandExprBits(*cur, msbFirst)) { return; }
  const int n = static_cast<int>(msbFirst.size());
  out.bits.resize(out.width);
  for (int j = 0; j < n && j < out.width; ++j) {
    out.bits[j] = msbFirst[n - 1 - j];
  }
  const bool isInput = out.dir != QLatin1String("output");
  resolveBits(out.bits, isInput, maps);
  for (ConnBit& b : out.bits) {
    if (b.kind == ConnBit::Net) { b.net = relName(b.net, rootPath); }
  }
}
}  // namespace top::verify::slangdetail
#endif
