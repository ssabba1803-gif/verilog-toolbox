#include <cstddef>
#include <string>
#include "TopLinkConcat.h"
#include "TopLinkConcatLex.h"

namespace vpe {
namespace topconcat {
namespace {
ParsedItem skipSlice(const std::string& raw) {
  ParsedItem out;
  out.kind = "skip";
  out.name = raw;
  out.warning = "비트 범위를 해석할 수 없음: " + raw;
  out.hint = "이 항목은 분해하지 않고 경고만 남깁니다";
  return out;
}
}  // namespace

bool isSlicedIdent(const std::string& raw) {
  const size_t br = raw.find('[');
  if (br == 0 || br == std::string::npos || raw.back() != ']') {
    return false;
  }
  return lex::isIdent(raw.substr(0, br));
}

ParsedItem sliceItem(const std::string& raw, size_t br,
                     const DeclMap& decls) {
  ParsedItem out;
  out.name = raw;
  const std::string id = raw.substr(0, br);
  if (!lex::sliceWidth(raw.substr(br), out.netBits, out.width)) {
    return skipSlice(raw);
  }
  out.kind = "signal";
  out.name = id;
  out.widthKnown = true;
  out.source = "명시";
  const auto it = decls.find(id);
  out.type = (it != decls.end() && !it->second.type.empty())
      ? it->second.type : "wire";
  return out;
}

}  // namespace topconcat
}  // namespace vpe
