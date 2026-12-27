#include "ConnectCollect.h"
#include "ConnectCollector.h"
#include "../scan/PathUtil.h"
#ifdef HIER_HAS_SLANG
#include <slang/ast/symbols/ValueSymbol.h>
#include <slang/ast/symbols/VariableSymbols.h>

namespace hv {
using namespace slang;
using namespace slang::ast;

void ConnCollector::handle(const InstanceSymbol& inst) {
  visitInstance(inst);
  visitDefault(inst);
}

void ConnCollector::handle(const NetSymbol& net) { addNet(net, "wire"); }

void ConnCollector::handle(const VariableSymbol& var) {
  addNet(var, "reg");
}

void ConnCollector::handle(const ContinuousAssignSymbol& ca) {
  addAssign(ca);
}

std::string ConnCollector::relFile(SourceLocation loc) const {
  const std::string raw(sm.getFileName(loc));
  return raw.empty() ? std::string() : makeRelative(raw, rootDir);
}

void ConnCollector::addKey(const std::string& k) {
  if (!k.empty()) { raw.keys.push_back(k); }
}

void ConnCollector::addNetRecord(const std::string& path, int width,
                                 const std::string& kind,
                                 SourceLocation loc) {
  if (path.empty()) { return; }
  RawConnNet rn;
  rn.symPath = path;
  rn.net.name = path;  // 정규화 이름은 finalize에서 채운다.
  rn.net.width = width < 1 ? 1 : width;
  rn.net.kind = kind;
  rn.net.file = relFile(loc);
  rn.net.line = static_cast<int>(sm.getLineNumber(loc));
  raw.nets.push_back(rn);
  addKey(path);
}

void collectConnections(const InstanceSymbol& top, const SourceManager& sm,
                        const std::string& rootDir, ConnectGraph& out) {
  RawConn raw;
  raw.topName = top.getHierarchicalPath();
  ConnCollector collector(top, sm, rootDir, raw);
  collector.visit(top);
  finalizeConnections(raw, out);
}

}  // namespace hv
#endif
