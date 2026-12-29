#include <QHash>
#include <QMap>
#include "verify/CompareShared.h"

namespace top::verify {
namespace cmpdetail {

namespace {

void compareInstance(const QString& inst, const QString& moduleName,
                     const QVector<const ExpPort*>& ports,
                     const ActualInstance* ai, const ExpectedTable& exp,
                     VerifyResult& res) {
  const int bits = expectedBitsOfInstance(exp, inst);
  if (ai == nullptr) {
    addInstanceRow(res, inst, moduleName,
        "인스턴스 누락: 모듈 " + moduleName, "인스턴스 " + moduleName,
        "(없음)", bits);
    return;
  }
  if (ai->moduleName != moduleName) {
    addInstanceRow(res, inst, moduleName,
        "모듈명 불일치: 기대 " + moduleName + ", 실제 " + ai->moduleName,
        moduleName, ai->moduleName, bits);
    return;
  }
  for (const ExpPort* p : ports) {
    comparePort(*p, findPort(*ai, p->port), res);
  }
  addExtraPorts(exp, *ai, res);
}

}  // namespace

void compareTopImpl(const ExpectedTable& exp, const RawTop& raw,
                    VerifyResult& res) {
  QHash<QString, const ActualInstance*> byName;
  for (const ActualInstance& ai : raw.instances) {
    byName.insert(ai.name, &ai);
  }
  QMap<QString, QVector<const ExpPort*>> portsByInst;
  for (const ExpPort& p : exp.ports) {
    portsByInst[p.instance].append(&p);
  }
  for (const QString& inst : exp.instanceOrder) {
    compareInstance(inst, exp.instanceModule.value(inst),
                    portsByInst.value(inst), byName.value(inst, nullptr),
                    exp, res);
  }
  for (const ActualInstance& ai : raw.instances) {
    if (exp.instanceModule.contains(ai.name)) { continue; }
    VerifyRow r;
    r.status = Status::Extra;
    r.instance = ai.name;
    r.moduleName = ai.moduleName;
    r.kind = QStringLiteral("instance");
    r.message = "top.v에만 있는 인스턴스: " + ai.moduleName;
    r.actual = ai.moduleName;
    r.topLine = ai.line;
    addRow(res, r);
  }
}

}  // namespace cmpdetail

void compareTop(const ExpectedTable& exp, const RawTop& raw,
                VerifyResult& res) {
  cmpdetail::compareTopImpl(exp, raw, res);
}

}  // namespace top::verify
