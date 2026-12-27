#include "validator/NetValidator.h"
#include "validator/NetInternal.h"

namespace top {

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
      checkSlicedNet(fixed, errors);
      continue;
    }
    if (checkTypeAndWidth(net, errors)) { continue; }
    out.nets.append(net);
    if (net.topType == "input") { checkInputNet(net, errors); continue; }
    if (net.topType == "output") { checkOutputNet(net, errors); continue; }
    if (net.topType == "wire") { checkWireNet(net, errors); }
  }
  checkNetNameClashes(collected.nets, modules, errors);
  checkParamNameClashes(collected.nets, collected.params, errors);
  return out;
}

}  // namespace top
