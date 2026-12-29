#include "validator/CondNetCheck.h"
#include <QSet>
#include "parser/NetSlice.h"
#include "validator/FpgaRules.h"
#include "validator/NetInternal.h"

namespace top {

void checkCondNets(const QVector<ModuleSource>& modules,
                   const QVector<NetInfo>& nets,
                   QVector<SourceError>& errors) {
  QSet<QString> declared;
  for (const NetInfo& net : nets) {
    for (const NetUse& use : net.uses) {
      if (use.condState != 2) { declared.insert(net.name); break; }
    }
  }
  for (const ModuleSource& m : modules) {
    for (const InputRow& row : m.rows) {
      if (row.cond.onKind != 3) { continue; }
      if (isAutoResetReg(row, nullptr)) { continue; }
      const NetTemplate tpl = parseNetTemplate(row.cond.onNet);
      if (!tpl.ok) { continue; }
      if (declared.contains(tpl.base)) { continue; }
      netdetail::addNetError(errors, m.fileName, row.excelRow,
          row.cond.col.toLatin1().constData(),
          QString("조건 열 '%1'의 넷 '%2'이(가) Top 넷으로 선언되지 "
                  "않았습니다.")
              .arg(row.cond.macro, row.cond.onNet),
          "Top Net Name으로 쓰이는 넷 이름이거나 기본 넷+1~4"
          "(예: rstn1~4) 리셋 복제 이름만 적으세요.");
    }
  }
}

}  // namespace top
