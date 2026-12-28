#include "TopLinkInternal.h"

#ifdef VPE_HAS_SLANG
#include <string>
#include "TopLinkConcat.h"
#include <slang/ast/symbols/PortSymbols.h>

namespace vpe {
namespace topdetail {
namespace {
using namespace slang;
using namespace slang::ast;

// 루트 Top 인스턴스 경로("top")를 떼어 낸 상대 인스턴스 경로.
std::string relativePath(const std::string& full,
                         const std::string& rootPath) {
  const std::string prefix = rootPath + ".";
  if (full.size() > prefix.size() &&
      full.compare(0, prefix.size(), prefix) == 0) {
    return full.substr(prefix.size());
  }
  return full;
}

// 포트 하나의 연결을 판정해 링크에 담는다.
void addPort(const InstanceSymbol& inst, const PortSymbol& port,
             TopInstanceLink& link) {
  TopPortLink out;
  out.portName = std::string(port.name);
  const PortConnection* pc = inst.getPortConnection(port);
  const Expression* e = pc != nullptr ? pc->getExpression() : nullptr;
  if (e == nullptr) {
    out.netName = "NC";
    link.ports.push_back(out);
    return;
  }
  out.netName = connText(*e);
  out.topType = topconcat::looksLikeConcat(out.netName)
      ? std::string("concat") : topTypeOf(*e);
  if (out.netName.empty()) {
    const Symbol* sym = unwrapConn(*e).getSymbolReference();
    out.netName = sym != nullptr ? std::string(sym->name) : "NC";
  }
  link.ports.push_back(out);
}
}  // namespace

TopInstanceLink collectInstance(const InstanceSymbol& inst,
                                const std::string& rootPath,
                                const SourceManager& sm) {
  TopInstanceLink link;
  link.path = relativePath(std::string(inst.getHierarchicalPath()),
                           rootPath);
  link.line = static_cast<int>(sm.getLineNumber(inst.location));
  for (const Symbol* ps : inst.body.getPortList()) {
    if (ps->kind == SymbolKind::Port) {
      addPort(inst, ps->as<PortSymbol>(), link);
    }
  }
  return link;
}
}  // namespace topdetail
}  // namespace vpe
#endif
