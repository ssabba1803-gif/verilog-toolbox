#include "verify/L2Internal.h"
#include <QHash>
#include "verify/ExpectedTable.h"
#include "parser/NetSlice.h"
#include "VerilogLiteral.h"
namespace top::verify::l2detail {
namespace {

void addInputBit(Model& m, const ExpPort& p, const ModuleSource* mod,
                 int bit) {
  const QString base = QString("dut.%1.%2").arg(p.instance, p.port);
  const QString labelBase = p.instance + "." + p.port;
  const QString label = bitTextRef(labelBase, bit, p.width);
  const QString ref = bitTextRef(base, bit, p.width);
  const QString norm = p.bitConst.value(bit);
  const QString net = p.netName.value(bit);
  if (norm.isEmpty() && net.isEmpty()) {
    m.skippedBits += 1;
    return;
  }
  if (norm.isEmpty()) {
    addNetSink(m, ref, label, net, p.netBit.value(bit));
    return;
  }
  QString cbit;
  const bool ok = p.kind == QLatin1String("concat")
      ? concatConstBit(mod, p.port, bit, cbit)
      : constBitOf(norm, bit, cbit);
  if (!ok) {
    m.skippedBits += 1;
    return;
  }
  addConstSink(m, ref, label, cbit);
}

void collectInputSinks(const ExpectedTable& exp, const BuildResult& b,
                       Model& m) {
  QHash<QString, const ModuleSource*> byInst;
  for (const ModuleSource& mod : b.modules) {
    byInst.insert(mod.instanceName, &mod);
  }
  for (const ExpPort& p : exp.ports) {
    if (p.kind == QLatin1String("top_logic")) {
      m.skippedBits += p.widthKnown ? p.width : 0;
      continue;
    }
    if (p.dir == QLatin1String("output")) { continue; }
    if (!p.widthKnown) {
      m.unresolved = true;
      m.unresolvedNotes << QString("%1.%2(%3)")
          .arg(p.instance, p.port, p.rawWidth);
      continue;
    }
    if (p.openNc) {
      m.skippedBits += p.width;
      continue;
    }
    const ModuleSource* mod = byInst.value(p.instance, nullptr);
    for (int bit = 0; bit < p.width; ++bit) {
      addInputBit(m, p, mod, bit);
    }
  }
}

void collectTopOutputSinks(Model& m) {
  for (const TopPort& p : m.topPorts) {
    if (p.dir != QLatin1String("output")) { continue; }
    for (int bit = 0; bit < p.width; ++bit) {
      const QString ref = bitTextRef(p.name, bit, p.width);
      addNetSink(m, ref, ref, p.name, bit);
    }
  }
}

}  // namespace

void collectSinks(const ExpectedTable& exp, const BuildResult& b, Model& m) {
  collectInputSinks(exp, b, m);
  collectTopOutputSinks(m);
}

}  // namespace top::verify::l2detail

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
    const toolbox::LiteralBits k = toolbox::verilogLiteralBits(c.topNet);
    if (!k.ok) { return false; }
    const int j = bit - tpl.lo;
    out = j < k.norm.size() ? QString(k.norm.at(k.norm.size() - 1 - j))
                            : QStringLiteral("0");
    return true;
  }
  return false;
}

}  // namespace top::verify::l2detail
