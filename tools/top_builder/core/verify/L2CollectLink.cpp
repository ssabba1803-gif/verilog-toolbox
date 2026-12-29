#include "verify/L2Internal.h"
#include "verify/ExpectedTable.h"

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
