#include "builder/InstanceExpand.h"
#include <QMap>
#include "builder/InstanceInternal.h"
#include "parser/VerilogKeywords.h"

namespace top {
namespace {

QString nameForSlot(const ModuleSource& def, int slot, int count,
                    const InstanceOptions& opt,
                    QVector<SourceError>& errors) {
  const QString custom = opt.names.value(slot).trimmed();
  const QString autoName = autoInstanceName(def.index, def.moduleName, slot,
                                            count);
  if (custom.isEmpty()) { return autoName; }
  if (isVerilogIdentifier(custom)) { return custom; }
  instdetail::settingsError(errors, def.fileName,
      QString("인스턴스 이름 '%1'이(가) 올바른 Verilog 식별자가 아닙니다.")
          .arg(custom),
      "영문/숫자/_/$만 쓰고 숫자로 시작하지 않게, 키워드는 피하세요.");
  return autoName;
}

void flagDuplicates(const QVector<ModuleSource>& instances,
                    QVector<SourceError>& errors) {
  QMap<QString, QString> seen;
  for (const ModuleSource& m : instances) {
    const auto it = seen.constFind(m.instanceName);
    if (it == seen.constEnd()) {
      seen.insert(m.instanceName, m.fileName);
      continue;
    }
    instdetail::settingsError(errors, m.fileName,
        QString("인스턴스 이름 '%1'이(가) %2의 인스턴스와 중복됩니다.")
            .arg(m.instanceName, it.value()),
        "인스턴스 이름을 다르게 바꾸거나 인스턴스 수를 줄이세요.");
  }
}

}  // namespace

QVector<ModuleSource> expandModuleInstances(
    const QVector<ModuleSource>& defs,
    const QMap<QString, InstanceOptions>& opts,
    QVector<SourceError>& errors) {
  QVector<ModuleSource> out;
  int nextId = 1;
  for (const ModuleSource& def : defs) {
    const InstanceOptions opt = opts.value(def.fileName);
    const int count = instdetail::checkedCount(def.fileName, opt, errors);
    for (int slot = 0; slot < count; ++slot) {
      ModuleSource inst;
      const QString name = nameForSlot(def, slot, count, opt, errors);
      instdetail::buildSlot(def, slot, count, opt, nextId++, name, inst,
                            errors);
      out.append(inst);
    }
  }
  flagDuplicates(out, errors);
  return out;
}

}  // namespace top
