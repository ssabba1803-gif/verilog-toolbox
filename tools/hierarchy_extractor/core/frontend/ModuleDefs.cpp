#include "ModuleDefs.h"
#include "../scan/PathUtil.h"
#include <algorithm>
#ifdef HIER_HAS_SLANG
#include <slang/text/SourceManager.h>
#include <slang/ast/symbols/CompilationUnitSymbols.h>

namespace hv {

void collectModuleDefs(const slang::ast::Compilation& comp,
                       const slang::SourceManager& sm,
                       const std::string& rootDir,
                       std::vector<ModuleDef>& defs,
                       std::vector<std::string>& duplicates) {
  for (const slang::ast::Symbol* sym : comp.getDefinitions()) {
    if (sym->kind != slang::ast::SymbolKind::Definition) { continue; }
    const auto& def = sym->as<slang::ast::DefinitionSymbol>();
    if (def.definitionKind != slang::ast::DefinitionKind::Module) {
      continue;
    }
    ModuleDef md;
    md.name = std::string(def.name);
    md.file = makeRelative(std::string(sm.getFileName(def.location)),
                           rootDir);
    md.line = static_cast<int>(sm.getLineNumber(def.location));
    defs.push_back(md);
  }
  std::sort(defs.begin(), defs.end(),
            [](const ModuleDef& a, const ModuleDef& b) {
              if (a.name != b.name) { return a.name < b.name; }
              if (a.file != b.file) { return a.file < b.file; }
              return a.line < b.line;
            });
  size_t i = 0;
  while (i < defs.size()) {
    size_t j = i + 1;
    while (j < defs.size() && defs[j].name == defs[i].name) { j++; }
    if (j - i > 1) {
      for (size_t k = i; k < j; k++) { defs[k].duplicate = true; }
      duplicates.push_back(defs[i].name);
    }
    i = j;
  }
}

}  // namespace hv
#endif
