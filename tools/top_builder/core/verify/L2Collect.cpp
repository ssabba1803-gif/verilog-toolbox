#include "verify/L2Internal.h"
#include "verify/ExpectedTable.h"
namespace top::verify::l2detail {

QString bitTextRef(const QString& base, int bit, int width) {
  if (width <= 1) { return base; }
  return QString("%1[%2]").arg(base).arg(bit);
}

QString netKey(const QString& net, int bit) {
  return net + "#" + QString::number(bit);
}

QString verilogZero(int width) {
  if (width <= 1) { return QStringLiteral("1'b0"); }
  return QString("%1'd0").arg(width);
}

QString tbModuleName(const QString& topName) {
  QString safe;
  for (const QChar c : topName) {
    const bool ok = c.isLetterOrNumber() || c == QLatin1Char('_');
    safe += ok ? c : QLatin1Char('_');
  }
  return "tb_" + safe + "_conn_check";
}

bool constBitOf(const QString& norm, int bit, QString& out) {
  const QString low = norm.toLower();
  for (const QChar c : low) {
    if (c == QLatin1Char('x') || c == QLatin1Char('z') ||
        c == QLatin1Char('?')) {
      return false;
    }
  }
  if (bit < 0 || bit >= low.size()) {
    out = QStringLiteral("0");
    return true;
  }
  out = low.at(low.size() - 1 - bit);
  return true;
}

void addDriver(Model& m, const QString& key, const QString& ref,
               const QString& initRef, int width, const QString& label) {
  if (key.isEmpty() || m.driverIndex.contains(key)) { return; }
  Driver d;
  d.key = key;
  d.ref = ref;
  d.initRef = initRef;
  d.width = width;
  d.label = label;
  m.driverIndex.insert(key, static_cast<int>(m.drivers.size()));
  m.drivers.append(d);
}

}  // namespace top::verify::l2detail

namespace top::verify::l2detail {

Model collectModel(const QString& topName, const BuildResult& excel) {
  Model m;
  m.topName = topName;
  m.tbModule = tbModuleName(topName);
  const ExpectedTable exp = buildExpected(excel);
  collectTopPorts(excel, m);
  collectStubOutputs(exp, m);
  collectSinks(exp, excel, m);
  for (int i = 0; i < m.sinks.size(); ++i) {
    Sink& s = m.sinks[i];
    if (s.isConst) { continue; }
    const QString key = netKey(s.net, s.netBit);
    if (!m.driverIndex.contains(key)) { continue; }
    s.hasDriver = true;
    s.driverKey = key;
    m.groups[key].append(i);
  }
  for (const Driver& d : m.drivers) {
    if (m.groups.contains(d.key)) { m.groupOrder << d.key; }
  }
  return m;
}

}  // namespace top::verify::l2detail
