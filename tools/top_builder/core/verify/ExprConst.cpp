#include "verify/SlangShared.h"

#ifdef TOP_VERIFY_HAS_SLANG
#include <slang/ast/Expression.h>
#include <slang/ast/types/Type.h>
#include <slang/numeric/ConstantValue.h>
#include <slang/numeric/SVInt.h>
#include "VerilogLiteral.h"

namespace top::verify::slangdetail {

using namespace slang;
using namespace slang::ast;

QString constNormOf(const Expression& e, bool& ok) {
  ok = false;
  const ConstantValue* cv = e.getConstant();
  if (cv == nullptr || !cv->isInteger()) { return QString(); }
  ok = true;
  const std::string txt =
      cv->integer().toString(LiteralBase::Binary, false);
  return toolbox::normalizeBinDigits(QString::fromStdString(txt));
}

bool constIntOf(const Expression& e, int& out) {
  const ConstantValue* cv = e.getConstant();
  if (cv == nullptr || !cv->isInteger()) { return false; }
  const auto v = cv->integer().as<int32_t>();
  if (!v.has_value()) { return false; }
  out = *v;
  return true;
}

void pushNetBit(QVector<ConnBit>& out, const QString& path, int bit) {
  ConnBit b;
  b.kind = ConnBit::Net;
  b.net = path;
  b.bit = bit;
  out.append(b);
}

bool appendConstBits(const QString& norm, int width, QVector<ConnBit>& out) {
  if (width < 1) { return false; }
  for (int i = 0; i < width; ++i) {
    ConnBit b;
    b.kind = ConnBit::Const;
    b.constNorm = norm;
    out.append(b);
  }
  return true;
}

bool appendWhole(const Expression& e, const Symbol& sym,
                 QVector<ConnBit>& out) {
  const int w = static_cast<int>(e.type->getBitWidth());
  if (w < 1) { return false; }
  const ConstantRange rg = e.type->getFixedRange();
  const QString path = QString::fromStdString(sym.getHierarchicalPath());
  for (int i = 0; i < w; ++i) {
    const int label = (rg.left >= rg.right) ? rg.left - i : rg.left + i;
    pushNetBit(out, path, label);
  }
  return true;
}

}  // namespace top::verify::slangdetail
#endif
