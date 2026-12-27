#include "SignalQuery.h"

namespace sig {
namespace {

bool allDigitsSpace(const std::string& s) {
  bool digit = false;
  for (char c : s) {
    if (c >= '0' && c <= '9') { digit = true; continue; }
    if (c == ' ') { continue; }
    return false;
  }
  return digit;
}

bool bracketContentOk(const std::string& s, size_t& i) {
  const size_t rb = s.find(']', i + 1);
  if (rb == std::string::npos) { return false; }
  if (!allDigitsSpace(s.substr(i + 1, rb - i - 1))) { return false; }
  i = rb + 1;
  return true;
}

// 생성 블록/배열 인덱스처럼 이름 안에 [0]이 박힌 계층 경로인지 검사한다.
bool embeddedNameOk(const std::string& s) {
  size_t i = 0;
  while (i < s.size()) {
    const char c = s[i];
    if (c == '[' && !bracketContentOk(s, i)) { return false; }
    if (c == '[') { continue; }
    if (c == ']') { return false; }
    ++i;
  }
  return true;
}

// lb 앞의 마지막 조각이 \식별자 처럼 아직 공백으로 끝나지 않은 이스케이프
// 이름이면 그 [ ]는 슬라이스가 아니라 이름의 일부다.
bool escapedOpen(const std::string& s, size_t lb) {
  const size_t ws = s.find_last_of(" \t", lb > 0 ? lb - 1 : 0);
  const size_t seg = ws == std::string::npos ? 0 : ws + 1;
  const size_t bs = s.find('\\', seg);
  return bs != std::string::npos && bs < lb;
}

}  // namespace

SignalQuery parseSignalQuery(const std::string& text) {
  SignalQuery q;
  const std::string s = trimText(text);
  if (s.empty()) { return q; }
  const size_t lb = s.rfind('[');
  if (lb == std::string::npos) {
    q.name = s;
    q.ok = true;
    return q;
  }
  if (s.back() != ']' && !embeddedNameOk(s)) { return q; }
  if (s.back() != ']') {
    q.name = s;
    q.ok = true;
    return q;
  }
  if (escapedOpen(s, lb)) {
    q.name = s;
    q.ok = true;
    return q;
  }
  q.name = trimText(s.substr(0, lb));
  const SliceRange r = parseSlice(s.substr(lb));
  if (q.name.empty() || !r.present) { return SignalQuery{}; }
  q.slice = r;
  q.ok = true;
  return q;
}

std::string displaySignal(const SignalQuery& q) {
  if (!q.slice.present) { return q.name; }
  return q.name + " " + q.slice.text();
}

}  // namespace sig
