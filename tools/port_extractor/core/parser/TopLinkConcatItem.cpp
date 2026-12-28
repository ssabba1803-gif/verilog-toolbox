#include <cstddef>
#include <string>
#include "TopLinkConcat.h"
#include "TopLinkConcatLex.h"

namespace vpe {
namespace topconcat {
ParsedItem sliceItem(const std::string& raw, size_t br,
                     const DeclMap& decls);
bool isSlicedIdent(const std::string& raw);

namespace {

void setSignalDecl(const std::string& name, const DeclMap& decls,
                   ParsedItem& out) {
  const auto it = decls.find(name);
  if (it == decls.end()) {
    out.width = 1;
    out.widthKnown = true;
    out.netBits = "[0]";
    out.source = "선언";
    out.type = "wire";
    out.warning = "신호 " + name + "의 선언을 Top에서 찾을 수 없음";
    out.hint = "Top에 선언을 추가하거나 연접 안에 비트 범위를 적으세요";
    return;
  }
  out.source = "선언";
  out.type = it->second.type.empty() ? "wire" : it->second.type;
  out.netBits = it->second.range;
  out.width = it->second.width;
  out.widthKnown = it->second.ok;
  if (!it->second.ok) {
    out.warning = "신호 " + name + "의 폭을 숫자로 계산할 수 없음";
    out.hint = "파라미터 폭을 상수로 정하거나 비트 범위를 적으세요";
  }
}

ParsedItem skipItem(const std::string& raw, const std::string& msg) {
  ParsedItem out;
  out.kind = "skip";
  out.name = raw;
  out.warning = msg + ": " + raw;
  out.hint = "이 항목은 분해하지 않고 경고만 남깁니다";
  return out;
}

}  // namespace

ParsedItem parseItem(const std::string& raw, const DeclMap& decls) {
  ParsedItem out;
  out.name = raw;
  if (raw.empty()) { return skipItem(raw, "빈 연접 항목"); }
  if (raw.find('{') != std::string::npos) {
    return skipItem(raw, "중첩/복제 연접은 분해하지 않음");
  }
  if (isSlicedIdent(raw)) {
    return sliceItem(raw, raw.find('['), decls);
  }
  if (lex::isIdent(raw)) {
    out.kind = "signal";
    setSignalDecl(raw, decls, out);
    return out;
  }
  int cw = 0;
  if (lex::sizedLiteral(raw, cw)) {
    out.kind = "const";
    out.width = cw;
    out.widthKnown = true;
    out.source = "상수";
    out.type = "const";
    return out;
  }
  if (lex::allDigits(raw)) {
    out = skipItem(raw, "폭 없는 상수");
    out.hint = "13'd0처럼 폭을 가진 상수로 적으세요";
    return out;
  }
  return skipItem(raw, "연산식 등은 분해하지 않음");
}

}  // namespace topconcat
}  // namespace vpe
