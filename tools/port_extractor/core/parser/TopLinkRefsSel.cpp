#include "TopLinkConnect.h"

#ifdef VPE_HAS_SLANG
#include <vector>
#include "TopLinkRefsInternal.h"
#include <slang/ast/expressions/SelectExpressions.h>
#include <slang/ast/types/Type.h>
#include <slang/numeric/ConstantValue.h>

namespace vpe {
namespace topdetail {
using namespace slang;
using namespace slang::ast;

void collectElement(const ElementSelectExpression& e,
                    std::vector<NetRef>& out) {
  int idx = 0;
  const bool ok = refConstInt(e.selector(), idx);
  std::vector<NetRef> base;
  collectConnRefs(e.value(), base);
  if (!ok) { appendRefs(base, out); return; }
  const Type& vt = *e.value().type;
  const int ew = static_cast<int>(
      vt.getArrayElementType() != nullptr ? e.type->getBitWidth() : 0);
  if (ew < 1) { appendRefs(base, out); return; }
  const ConstantRange rg = vt.getFixedRange();
  const int rel = rg.isLittleEndian() ? idx - rg.right : rg.right - idx;
  if (rel < 0) { appendRefs(base, out); return; }
  applyBitRange(base, rel * ew, rel * ew + ew - 1, out);
}

void collectRange(const RangeSelectExpression& e,
                  std::vector<NetRef>& out) {
  int l = 0;
  int r = 0;
  const bool ok = refConstInt(e.left(), l) && refConstInt(e.right(), r);
  std::vector<NetRef> base;
  collectConnRefs(e.value(), base);
  if (!ok || l < r) { appendRefs(base, out); return; }
  const ConstantRange rg = e.value().type->getFixedRange();
  const int lo = rg.isLittleEndian() ? r - rg.right : rg.right - l;
  const int hi = rg.isLittleEndian() ? l - rg.right : rg.right - r;
  if (lo < 0 || hi < 0) { appendRefs(base, out); return; }
  applyBitRange(base, lo, hi, out);
}
}  // namespace topdetail
}  // namespace vpe
#endif
