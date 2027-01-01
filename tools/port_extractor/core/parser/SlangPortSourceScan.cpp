#include "SlangPortSourceInternal.h"
#include <algorithm>
#include <cctype>

namespace vpe {
namespace slangdetail {
namespace srcscan {
namespace {
size_t lastAtOrBefore(const std::vector<size_t>& pos, size_t limit) {
  auto it = std::upper_bound(pos.begin(), pos.end(), limit);
  if (it == pos.begin()) { return std::string::npos; }
  return *(it - 1);
}
size_t declKeywordLen(const std::string& clean, size_t pos) {
  if (clean.compare(pos, 6, "output") == 0) { return 6; }
  if (clean.compare(pos, 3, "ref") == 0) { return 3; }
  return 5;
}
}  // namespace
bool ident(char c) {
  return std::isalnum(static_cast<unsigned char>(c)) || c == '_' || c == '$';
}
std::string bracketsBetween(const std::string& text, size_t a, size_t b) {
  std::string out;
  for (size_t i = a; i < b;) {
    size_t lb = text.find('[', i);
    if (lb == std::string::npos || lb >= b) { break; }
    size_t rb = text.find(']', lb);
    if (rb == std::string::npos || rb >= b) { break; }
    out += text.substr(lb, rb - lb + 1);
    i = rb + 1;
  }
  return out;
}
// 배열 범위 뒤 선언 구분자(, ; ))를 괄호·대괄호 깊이 0에서만 찾는다.
size_t declStop(const std::string& text, size_t from) {
  int brackets = 0;
  int parens = 0;
  for (size_t i = from; i < text.size(); ++i) {
    const char c = text[i];
    if (c == '[') { ++brackets; continue; }
    if (c == ']') { brackets = brackets > 0 ? brackets - 1 : 0; continue; }
    if (c == '(') { ++parens; continue; }
    if (c == ')' && parens > 0) { --parens; continue; }
    if (c == ')' && brackets == 0) { return i; }
    if ((c == ',' || c == ';') && brackets == 0 && parens == 0) {
      return i;
    }
  }
  return text.size();
}
size_t exactName(const std::string& line, const std::string& name,
                 size_t column) {
  bool atColumn = column > 0 && column - 1 + name.size() <= line.size();
  if (atColumn && line.compare(column - 1, name.size(), name) == 0 &&
      (column == 1 || !ident(line[column - 2])) &&
      (column - 1 + name.size() == line.size() ||
       !ident(line[column - 1 + name.size()]))) {
    return column - 1;
  }
  size_t p = line.find(name);
  while (p != std::string::npos &&
         ((p > 0 && ident(line[p - 1])) ||
          (p + name.size() < line.size() && ident(line[p + name.size()])))) {
    p = line.find(name, p + 1);
  }
  return p;
}
// 문장 경계: 이전의 깊이 0인 ; ) 또는 module 키워드 다음부터만 찾는다.
size_t statementStart(const SourceSnapshot& snap, size_t before) {
  size_t lo = 0;
  const size_t semi = lastAtOrBefore(snap.semiPos, before);
  if (semi != std::string::npos) { lo = semi + 1; }
  const size_t close = lastAtOrBefore(snap.rparenPos, before);
  if (close != std::string::npos && close + 1 > lo) { lo = close + 1; }
  const size_t mod = before >= 6
      ? lastAtOrBefore(snap.modulePos, before - 6) : std::string::npos;
  if (mod != std::string::npos && mod > lo) { lo = mod; }
  return lo;
}
// clean은 주석·문자열을 공백으로 가린 사본이라 그대로 검색해도 안전하다.
size_t lastDeclKeyword(const SourceSnapshot& snap, size_t before) {
  const size_t lo = statementStart(snap, before);
  auto it = std::upper_bound(snap.declPos.begin(), snap.declPos.end(),
                             before);
  while (it != snap.declPos.begin()) {
    --it;
    const size_t p = *it;
    if (p < lo) { return std::string::npos; }
    if (p + declKeywordLen(snap.clean, p) <= before) { return p; }
  }
  return std::string::npos;
}
}  // namespace srcscan
}  // namespace slangdetail
}  // namespace vpe
