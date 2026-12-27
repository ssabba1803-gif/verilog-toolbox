#include "ConnectSelect.h"
#ifdef HIER_HAS_SLANG
#include <slang/numeric/ConstantValue.h>
#include <slang/ast/types/Type.h>

namespace hv {
namespace {

using namespace slang;
using namespace slang::ast;

std::string rangeText(int lo, int hi) {
  if (lo == hi) { return "[" + std::to_string(lo) + "]"; }
  return "[" + std::to_string(hi) + ":" + std::to_string(lo) + "]";
}

}  // namespace

bool refConstInt(const Expression& e, int& out) {
  const ConstantValue* cv = e.getConstant();
  if (cv == nullptr || !cv->isInteger()) { return false; }
  const auto v = cv->integer().as<int32_t>();
  out = v.value_or(0);
  return v.has_value();
}

void appendRefs(const std::vector<ConnRef>& base, std::vector<ConnRef>& out) {
  out.insert(out.end(), base.begin(), base.end());
}

void applyBitRange(const std::vector<ConnRef>& base, int selLo, int selHi,
                   std::vector<ConnRef>& out) {
  const int lo0 = selLo < selHi ? selLo : selHi;
  const int hi0 = selLo < selHi ? selHi : selLo;
  for (ConnRef r : base) {
    const int off = r.lo < 0 ? 0 : r.lo;
    r.lo = off + lo0;
    r.hi = off + hi0;
    r.slice = rangeText(r.lo, r.hi);
    out.push_back(r);
  }
}

// 다차원 packed/unpacked 선택은 원소 폭을 곱해 실제 비트 범위로 바꾼다.
void collectElement(const ElementSelectExpression& e,
                    std::vector<ConnRef>& out) {
  int idx = 0;
  const bool ok = refConstInt(e.selector(), idx);
  std::vector<ConnRef> base;
  collectConnRefs(e.value(), base);
  if (!ok) { appendRefs(base, out); return; }
  const Type& vt = *e.value().type;
  const int ew = static_cast<int>(vt.getArrayElementType() != nullptr
                                      ? e.type->getBitWidth() : 0);
  if (ew < 1) { appendRefs(base, out); return; }
  const ConstantRange rg = vt.getFixedRange();
  const int rel = rg.isLittleEndian() ? idx - rg.right : rg.right - idx;
  if (rel < 0) { appendRefs(base, out); return; }
  applyBitRange(base, rel * ew, rel * ew + ew - 1, out);
}

void collectRange(const RangeSelectExpression& e, std::vector<ConnRef>& out) {
  int l = 0;
  int r = 0;
  const bool ok = refConstInt(e.left(), l) && refConstInt(e.right(), r);
  std::vector<ConnRef> base;
  collectConnRefs(e.value(), base);
  if (!ok || l < r) { appendRefs(base, out); return; }
  const ConstantRange rg = e.value().type->getFixedRange();
  const int lo = rg.isLittleEndian() ? r - rg.right : rg.right - l;
  const int hi = rg.isLittleEndian() ? l - rg.right : rg.right - r;
  if (lo < 0 || hi < 0) { appendRefs(base, out); return; }
  applyBitRange(base, lo, hi, out);
}

}  // namespace hv
#endif
