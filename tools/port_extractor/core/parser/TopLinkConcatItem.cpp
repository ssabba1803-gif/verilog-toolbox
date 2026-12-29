#include <cstddef>
#include <cstdlib>
#include <string>
#include "TopLinkConcat.h"
#include "VerilogLiteral.h"
#include <QString>

namespace vpe {
namespace topconcat {
namespace {

std::string trimItemText(const std::string& s) {
  size_t a = 0;
  size_t b = s.size();
  while (a < b && s[a] == ' ') { ++a; }
  while (b > a && s[b - 1] == ' ') { --b; }
  return s.substr(a, b - a);
}

void setSignalDecl(const std::string& name, const DeclMap& decls,
                   ParsedItem& out) {
  const auto it = decls.find(name);
  out.kind = "signal";
  out.source = "선언";
  if (it == decls.end()) {
    // 선언 없는 신호는 폭을 확정하지 않는다(비트 배정·생성 차단).
    out.widthKnown = false;
    out.type = "wire";
    out.warning = "신호 " + name + "의 선언을 Top에서 찾을 수 없음";
    out.hint = "Top에 선언을 추가하거나 연접 안에 비트 범위를 적으세요";
    return;
  }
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
  out.type = "skip";
  out.warning = msg + ": " + raw;
  out.hint = "이 항목은 분해하지 않고 경고만 남깁니다";
  return out;
}

// {N{상수}} 복제 항목을 N×폭 상수 리터럴 하나로 바꾼다.
ParsedItem replicateConst(const std::string& raw, const ParsedItem& inner,
                          int count) {
  const toolbox::LiteralBits b =
      toolbox::verilogLiteralBits(QString::fromStdString(inner.name));
  if (!b.ok || b.bits.isEmpty()) {
    return skipItem(raw, "복제 상수를 해석할 수 없음");
  }
  QString bits;
  for (int i = 0; i < count; ++i) { bits += b.bits; }
  ParsedItem out = inner;
  out.name = QString("%1'b%2").arg(bits.size()).arg(bits).toStdString();
  out.width = static_cast<int>(bits.size());
  out.widthKnown = true;
  return out;
}

// {N{신호}} · {N{상수}} 복제 연접. 중첩 연접은 분해하지 않는다.
ParsedItem parseReplicated(const std::string& raw, const DeclMap& decls) {
  std::string s = trimItemText(raw);
  if (s.size() >= 2 && s.front() == '{' && s.back() == '}') {
    s = trimItemText(s.substr(1, s.size() - 2));
  }
  const size_t br = s.find('{');
  if (br == std::string::npos || s.back() != '}') {
    return skipItem(raw, "중첩 연접은 분해하지 않음");
  }
  const std::string countText = trimItemText(s.substr(0, br));
  const std::string inner = trimItemText(s.substr(br + 1, s.size() - br - 2));
  if (!lex::allDigits(countText) || inner.empty() ||
      inner.find('{') != std::string::npos ||
      inner.find(',') != std::string::npos) {
    return skipItem(raw, "중첩 연접은 분해하지 않음");
  }
  const int count = static_cast<int>(std::strtol(countText.c_str(), nullptr,
                                                 10));
  if (count <= 0 || count > 65536) {
    return skipItem(raw, "복제 횟수를 해석할 수 없음");
  }
  const ParsedItem innerItem = parseItem(inner, decls);
  if (innerItem.kind == "skip") {
    ParsedItem out = skipItem(raw, "복제 안 항목을 분해하지 않음");
    out.hint = innerItem.hint;
    return out;
  }
  if (innerItem.kind == "const") {
    return replicateConst(raw, innerItem, count);
  }
  ParsedItem out = innerItem;
  if (!out.widthKnown || out.width <= 0) { return out; }
  const long long w = static_cast<long long>(out.width) * count;
  if (w > 65536) { return skipItem(raw, "복제 폭이 너무 큼"); }
  out.width = static_cast<int>(w);
  return out;
}

}  // namespace

ParsedItem parseItem(const std::string& raw, const DeclMap& decls) {
  ParsedItem out;
  out.name = raw;
  if (raw.empty()) { return skipItem(raw, "빈 연접 항목"); }
  if (raw.find('{') != std::string::npos) {
    return parseReplicated(raw, decls);
  }
  if (isSlicedIdent(raw)) {
    return sliceItem(raw, raw.find('['), decls);
  }
  if (lex::isIdent(raw)) {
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
