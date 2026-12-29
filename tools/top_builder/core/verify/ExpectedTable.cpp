#include "verify/ExpectedTable.h"
#include "parser/NetSlice.h"
#include "parser/TokenRules.h"
#include "VerilogLiteral.h"
#include "verify/ExpectedTable.h"

namespace top::verify {
namespace exptable {
QString portKey(const QString& instance, const QString& port) {
  return instance + "#" + port;
}
QString kindOf(const InputRow& row) {
  if (!row.checkNote.trimmed().isEmpty()) {
    return QStringLiteral("top_logic");
  }
  if (row.isNc) { return QStringLiteral("nc"); }
  if (row.isConst) { return QStringLiteral("const"); }
  if (row.isConcat) { return QStringLiteral("concat"); }
  if (row.sliced) { return QStringLiteral("slice"); }
  return QStringLiteral("net");
}
bool fillPlain(ExpPort& p, const InputRow& row) {
  if (p.width < 1) { return false; }
  p.netName.resize(p.width);
  p.netBit.resize(p.width);
  p.bitConst.fill(QString(), p.width);
  p.bitRaw.fill(QString(), p.width);
  if (row.isNc) {
    p.openNc = true;
    return true;
  }
  if (row.isConst) {
    const toolbox::LiteralBits c =
        toolbox::verilogLiteralBits(row.topNet);
    const QString norm = c.ok ? c.norm : ("?" + row.topNet);
    p.bitConst.fill(norm, p.width);
    p.bitRaw.fill(row.topNet, p.width);
    return true;
  }
  const QString base = row.netBase.isEmpty() ? row.topNet : row.netBase;
  for (int b = 0; b < p.width; ++b) {
    p.netName[b] = base;
    p.netBit[b] = row.sliced ? row.sliceLo + b : b;
  }
  return true;
}
void addPort(ExpectedTable& table, const ModuleSource& m,
             const InputRow& row) {
  ExpPort p;
  p.instance = m.instanceName;
  p.moduleName = m.moduleName;
  p.port = row.signal;
  p.dir = row.direction;
  p.kind = kindOf(row);
  p.file = m.fileName;
  p.rawWidth = row.bitDepth;
  p.excelRow = row.excelRow;
  p.widthKnown = parseWidthInt(row.bitDepth, p.width);
  const bool manual = p.kind == QLatin1String("top_logic");
  const bool filled = manual || !p.widthKnown ||
      (p.kind == QLatin1String("concat")
           ? fillExpectedBits(p, m, row) : fillPlain(p, row));
  if (!filled) { p.widthKnown = false; }
  table.ports.append(p);
  table.hasPort.insert(portKey(p.instance, p.port), true);
}
}  // namespace exptable

bool parseWidthInt(const QString& bitDepth, int& out) {
  const QString text = bitDepth.trimmed();
  if (!isAllDigits(text)) { return false; }
  return smallIntValue(text, kMaxPortWidth, out) && out >= 1;
}

ExpectedTable buildExpected(const BuildResult& build) {
  ExpectedTable table;
  for (const ModuleSource& m : build.modules) {
    if (!table.instanceModule.contains(m.instanceName)) {
      table.instanceOrder << m.instanceName;
      table.instanceModule.insert(m.instanceName, m.moduleName);
    }
    for (const InputRow& row : m.rows) {
      exptable::addPort(table, m, row);
    }
  }
  return table;
}
}  // namespace top::verify
