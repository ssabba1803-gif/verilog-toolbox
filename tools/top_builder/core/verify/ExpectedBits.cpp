#include "verify/ExpectedTable.h"
#include "parser/NetSlice.h"
#include "VerilogLiteral.h"

namespace top::verify {
namespace expbits {

bool parseRange(const QString& text, int& hi, int& lo) {
  const NetTemplate tpl = parseNetTemplate(text);
  if (!tpl.ok || !tpl.sliced) { return false; }
  hi = tpl.hi;
  lo = tpl.lo;
  return true;
}

void fillConstItem(ExpPort& p, const ConcatRow& c, int pl, int w) {
  const toolbox::LiteralBits k = toolbox::verilogLiteralBits(c.topNet);
  const QString norm = k.ok ? k.norm : ("?" + c.topNet);
  for (int j = 0; j < w; ++j) {
    const int pb = pl + j;
    if (pb < 0 || pb >= p.width) { continue; }
    p.bitConst[pb] = norm;
    p.bitRaw[pb] = c.topNet;
  }
}

void fillNetItem(ExpPort& p, const ConcatRow& c, int pl, int w) {
  int nh = 0;
  int nl = 0;
  if (!parseRange(c.topNet + c.netBits, nh, nl)) { return; }
  for (int j = 0; j < w; ++j) {
    const int pb = pl + j;
    if (pb < 0 || pb >= p.width) { continue; }
    p.netName[pb] = c.topNet;
    p.netBit[pb] = nl + j;
  }
}

bool addConcatItem(ExpPort& p, const ConcatRow& c) {
  int ph = 0;
  int pl = 0;
  if (!parseRange(QStringLiteral("p") + c.portBits, ph, pl)) { return true; }
  const int w = ph - pl + 1;
  if (c.type.toLower() == QLatin1String("const")) {
    fillConstItem(p, c, pl, w);
    return true;
  }
  fillNetItem(p, c, pl, w);
  return true;
}

}  // namespace expbits

bool fillExpectedBits(ExpPort& p, const ModuleSource& module,
                      const InputRow& row) {
  if (p.width < 1) { return false; }
  p.netName.fill(QString(), p.width);
  p.netBit.fill(-1, p.width);
  p.bitConst.fill(QString(), p.width);
  p.bitRaw.fill(QString(), p.width);
  for (const ConcatRow& c : module.concatRows) {
    if (c.port != row.signal) { continue; }
    expbits::addConcatItem(p, c);
  }
  return true;
}

}  // namespace top::verify
