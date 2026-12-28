#include "VerilogKeywordRule.h"
#include "ReservedKeywords.h"

namespace vpe {
bool isSvKeywordWord(const std::string& w) {
  return toolbox::isSystemVerilogKeyword(w);
}

bool isIdentifierUse(const std::vector<KwTok>& toks, size_t k) {
  const std::string& w = toks[k].text;
  const bool ambiguous = w == "do" || w == "ref" || w == "sequence" ||
                         w == "property";
  if (ambiguous) { return kwdetail::ambiguousIdentifier(toks, k); }
  return kwdetail::namePosition(toks, k) ||
         kwdetail::operandPosition(toks, k);
}
}  // namespace vpe
