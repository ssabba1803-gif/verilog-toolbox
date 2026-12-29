#include <QMap>
#include "parser/NetSlice.h"
#include "parser/TokenRules.h"
#include "validator/FpgaRules.h"
#include "validator/NetInternal.h"

namespace top {
namespace netdetail {
namespace {

NetUse makeUse(const ModuleSource& m, const InputRow& row) {
  NetUse use;
  use.moduleIndex = m.instanceId > 0 ? m.instanceId : m.index;
  use.moduleName = m.moduleName;
  use.instanceName = m.instanceName;
  use.fileName = m.fileName;
  use.excelRow = row.excelRow;
  use.subDirection = row.direction;
  use.topType = row.topType;
  use.bitDepth = row.bitDepth;
  use.sliced = row.sliced;
  use.sliceHi = row.sliceHi;
  use.sliceLo = row.sliceLo;
  use.logic = !row.checkNote.trimmed().isEmpty();
  return use;
}

void addUse(Collected& out, QMap<QString, int>& indexByName,
            const QString& key, const NetUse& use) {
  const int at = indexByName.value(key, -1);
  if (at < 0) {
    NetInfo info;
    info.name = key;
    info.topType = use.topType;
    info.bitDepth = use.bitDepth;
    info.sliced = use.sliced;
    info.hasLogic = use.logic;
    info.uses.append(use);
    indexByName.insert(key, static_cast<int>(out.nets.size()));
    out.nets.append(info);
    return;
  }
  if (use.sliced) { out.nets[at].sliced = true; }
  if (use.logic) { out.nets[at].hasLogic = true; }
  out.nets[at].uses.append(use);
}

// 조건 열이 ON일 때 다른 넷으로 연결되는 행의 ON 사용을 더한다.
void addCondNetUse(Collected& out, QMap<QString, int>& indexByName,
                   const ModuleSource& m, const InputRow& row) {
  if (!condConnectsNet(row)) { return; }
  if (isAutoResetReg(row, nullptr)) { return; }
  const QString onNet = row.cond.onNet.trimmed();
  if (row.isNet && onNet == row.topNet.trimmed()) { return; }
  const NetTemplate tpl = parseNetTemplate(onNet);
  if (!tpl.ok) { return; }
  NetUse use = makeUse(m, row);
  use.sliced = tpl.sliced;
  use.sliceHi = tpl.hi;
  use.sliceLo = tpl.lo;
  use.condState = 2;
  use.condMacro = row.cond.macro;
  addUse(out, indexByName, tpl.base, use);
}

void combineNetCond(Collected& out) {
  for (NetInfo& net : out.nets) {
    bool anyAlways = false;
    bool same = true;
    int st = -1;
    QString mac;
    for (const NetUse& use : net.uses) {
      if (use.condState == 0) { anyAlways = true; break; }
      if (st < 0) {
        st = use.condState;
        mac = use.condMacro;
      } else if (st != use.condState || mac != use.condMacro) {
        same = false;
      }
    }
    if (anyAlways || !same || st <= 0) { continue; }
    net.condState = st;
    net.condMacro = mac;
  }
}

}  // namespace

Collected collectNets(const QVector<ModuleSource>& modules) {
  Collected out;
  QMap<QString, int> indexByName;
  for (const ModuleSource& m : modules) {
    for (const InputRow& row : m.rows) {
      if (!row.valid) { continue; }
      for (const QString& p : identifiersIn(row.bitDepth)) {
        if (!out.params.contains(p)) { out.params.append(p); }
      }
      if (row.isNet) {
        const QString key = row.netBase.isEmpty() ? row.topNet : row.netBase;
        NetUse use = makeUse(m, row);
        const bool omit = row.cond.onKind == 2;
        use.condState = omit ? 1 : 0;
        use.condMacro = omit ? row.cond.macro : QString();
        addUse(out, indexByName, key, use);
      }
      addCondNetUse(out, indexByName, m, row);
    }
  }
  for (const ModuleSource& m : modules) {
    addConcatUses(out, indexByName, m);
  }
  combineNetCond(out);
  return out;
}

}  // namespace netdetail
}  // namespace top
