#include "verify/L2Internal.h"
#include "parser/NetSlice.h"
#include "verify/ConstLiteral.h"

namespace top::verify::l2detail {

void addConstSink(Model& m, const QString& ref, const QString& label,
                  const QString& bit) {
  Sink s;
  s.isConst = true;
  s.ref = ref;
  s.label = label;
  s.constBit = bit;
  m.sinks.append(s);
}

void addNetSink(Model& m, const QString& ref, const QString& label,
                const QString& net, int netBit) {
  Sink s;
  s.ref = ref;
  s.label = label;
  s.net = net;
  s.netBit = netBit;
  m.sinks.append(s);
}

bool concatConstBit(const ModuleSource* mod, const QString& port, int bit,
                    QString& out) {
  if (mod == nullptr) { return false; }
  for (const ConcatRow& c : mod->concatRows) {
    if (c.port != port || c.type.toLower() != QLatin1String("const")) {
      continue;
    }
    const NetTemplate tpl = parseNetTemplate("p" + c.portBits);
    if (!tpl.ok || !tpl.sliced) { continue; }
    const int w = tpl.hi - tpl.lo + 1;
    if (bit < tpl.lo || bit >= tpl.lo + w) { continue; }
    const ParsedConst k = parseVerilogConst(c.topNet);
    if (!k.ok) { return false; }
    const int j = bit - tpl.lo;
    out = j < k.norm.size() ? QString(k.norm.at(k.norm.size() - 1 - j))
                            : QStringLiteral("0");
    return true;
  }
  return false;
}

}  // namespace top::verify::l2detail
