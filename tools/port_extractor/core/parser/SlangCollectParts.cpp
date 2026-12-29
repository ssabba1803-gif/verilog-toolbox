#include "SlangCollectInternal.h"
#include <string>
#include <string_view>
#ifdef VPE_HAS_SLANG
#include <cstdint>
#include <optional>
#include <slang/ast/symbols/CompilationUnitSymbols.h>
#include <slang/ast/symbols/ParameterSymbols.h>
#include <slang/diagnostics/DiagnosticEngine.h>

namespace vpe {
namespace slangdetail {
using namespace slang;

std::string dirText(ast::ArgumentDirection dir) {
  switch (dir) {
    case ast::ArgumentDirection::In: return "input";
    case ast::ArgumentDirection::Out: return "output";
    case ast::ArgumentDirection::InOut: return "inout";
    case ast::ArgumentDirection::Ref: return "ref";
  }
  return "";
}

std::string diagCodeText(const Diagnostic& d) {
  const std::string_view name = slang::toString(d.code);
  if (!name.empty()) { return "slang:" + std::string(name); }
  return "slang:" + std::to_string(d.code.getCode());
}

void collectDiags(ast::Compilation& comp, const SourceManager& sm,
                  FrontendResult& res) {
  slang::DiagnosticEngine engine(sm);
  const auto& all = comp.getAllDiagnostics();
  // 깊게 깨진 파일은 진단이 수만 건 나올 수 있다. 앞의 cap건만 남겨
  // 화면·저장이 멈추지 않게 하고, 전체 건수를 요약 진단으로 알린다.
  constexpr int kDiagCap = 200;
  auto pushDiag = [&](const Diagnostic& d) {
    RawDiagnostic rd;
    rd.code = diagCodeText(d);
    rd.isWarning = !d.isError();
    rd.line = static_cast<int>(sm.getLineNumber(d.location));
    rd.column = static_cast<int>(sm.getColumnNumber(d.location));
    rd.file = std::string(sm.getFileName(d.location));
    rd.message = engine.formatMessage(d);
    res.diagnostics.push_back(rd);
  };
  // 오류를 먼저 채우고, 남는 자리에 경고를 채운다.
  int kept = 0;
  for (const Diagnostic& d : all) {
    if (!d.isError()) { continue; }
    if (kept >= kDiagCap) { break; }
    pushDiag(d);
    ++kept;
  }
  for (const Diagnostic& d : all) {
    if (kept >= kDiagCap) { break; }
    if (d.isError()) { continue; }
    pushDiag(d);
    ++kept;
  }
  if (static_cast<int>(all.size()) > kDiagCap) {
    RawDiagnostic rd;
    rd.code = "vpe-diag-cap";
    rd.isWarning = true;
    rd.message = "진단이 너무 많아 처음 " + std::to_string(kDiagCap) +
                 "건만 표시합니다(전체 " + std::to_string(all.size()) +
                 "건).";
    res.diagnostics.push_back(rd);
  }
}

void fillInterfacePort(const ast::InterfacePortSymbol& p,
                       const SourceManager& sm, RawPort& out) {
  const std::string iface =
      p.interfaceDef ? std::string(p.interfaceDef->name) : "interface";
  out.name = std::string(p.name);
  out.direction = "interface";
  out.isInterface = true;
  out.interfaceName = iface;
  out.dataType = iface;
  out.sourceLine = static_cast<int>(sm.getLineNumber(p.location));
  out.sourceColumn = static_cast<int>(sm.getColumnNumber(p.location));
  out.typeText = iface;
  if (!p.modport.empty()) { out.typeText += "." + std::string(p.modport); }
  out.declaration = out.direction + " " + out.typeText + " " + out.name;
}

void collectOne(const ast::InstanceSymbol& inst, const SourceManager& sm,
                RawModule& m) {
  for (const ast::Symbol* sym : inst.body.getPortList()) {
    RawPort rp;
    if (sym->kind == ast::SymbolKind::Port) {
      fillPort(sym->as<ast::PortSymbol>(), sm, rp);
      m.ports.push_back(rp);
      continue;
    }
    if (sym->kind == ast::SymbolKind::InterfacePort) {
      fillInterfacePort(sym->as<ast::InterfacePortSymbol>(), sm, rp);
      m.ports.push_back(rp);
    }
  }
  for (const ast::Symbol& member : inst.body.members()) {
    if (member.kind != ast::SymbolKind::Parameter) { continue; }
    const auto& p = member.as<ast::ParameterSymbol>();
    const ConstantValue& v = p.getValue();
    // 정수로 확정된 값만 기록한다. 문자열·64비트 초과 값을 0으로 바꾸지 않는다.
    auto n = v.isInteger() ? v.integer().as<int64_t>()
                           : std::optional<int64_t>{};
    if (n.has_value()) { m.parameters[std::string(p.name)] = *n; }
  }
}
}  // namespace slangdetail
}  // namespace vpe
#endif
