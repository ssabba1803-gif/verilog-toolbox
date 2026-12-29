#include "validator/NetValidator.h"
#include "validator/CondNetCheck.h"
#include "validator/NetInternal.h"

namespace top {
namespace {
void checkSlicedMaybe(const NetInfo& n, QVector<SourceError>& e) {
  if (n.hasLogic) { return; }
  netdetail::checkSlicedNet(n, e);
}
}  // namespace

NetCheckOutput validateNets(const QVector<ModuleSource>& modules,
                            QVector<SourceError>& errors) {
  using namespace netdetail;
  NetCheckOutput out;
  Collected collected = collectNets(modules);
  out.params = collected.params;
  for (const NetInfo& net : collected.nets) {
    NetInfo fixed = net;
    const bool widthOk = !net.sliced || finalizeSlicedNet(fixed, errors);
    if (!widthOk) { continue; }
    if (net.sliced) {
      out.nets.append(fixed);
      checkSlicedMaybe(fixed, errors);
      continue;
    }
    if (checkTypeAndWidth(net, errors)) { continue; }
    out.nets.append(net);
    if (net.hasLogic) { continue; }
    if (net.topType == "input") { checkInputNet(net, errors); continue; }
    if (net.topType == "output") { checkOutputNet(net, errors); continue; }
    if (isWireNetType(net.topType)) { checkWireNet(net, errors); }
  }
  checkNetNameClashes(collected.nets, modules, errors);
  checkParamNameClashes(collected.nets, collected.params, errors);
  checkCondNets(modules, out.nets, errors);
  return out;
}

}  // namespace top
