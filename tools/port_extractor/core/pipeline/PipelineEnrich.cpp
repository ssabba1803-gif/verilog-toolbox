#include <string>
#include <unordered_map>
#include <vector>
#include "../file_guard/PathUtil.h"
#include "PipelineInternal.h"

namespace vpe {
namespace pipeline {
namespace {
// 한 줄에서 앞뒤 공백을 빼고 UTF-8 100자까지만 잘라 보여 준다.
// 줄 전체(수십 KB)를 복사하지 않도록 위치만 받아 조각만 만든다.
std::string trimSnippet(const std::string& t, size_t a, size_t b) {
  while (a < b && (t[a] == ' ' || t[a] == '\t' || t[a] == '\r')) { ++a; }
  while (b > a && (t[b - 1] == ' ' || t[b - 1] == '\t' ||
                   t[b - 1] == '\r')) {
    --b;
  }
  size_t cut = a;
  int chars = 0;
  while (cut < b && chars < 100) {
    const unsigned char c = static_cast<unsigned char>(t[cut]);
    size_t len = 1;
    if (c >= 0xF0) { len = 4; }
    else if (c >= 0xE0) { len = 3; }
    else if (c >= 0xC0) { len = 2; }
    if (cut + len > b) { break; }
    cut += len;
    ++chars;
  }
  std::string out = t.substr(a, cut - a);
  if (cut < b) { out += "..."; }
  return out;
}

const std::string* textFor(const PreparedInputs& prep,
                           const std::string& file) {
  const auto exact = prep.sourceByOrig.find(file);
  if (exact != prep.sourceByOrig.end()) { return &exact->second; }
  const std::string key = pathKey(file);
  for (const auto& kv : prep.sourceByOrig) {
    if (pathKey(kv.first) == key) { return &kv.second; }
  }
  return nullptr;
}

std::vector<size_t> lineStartsOf(const std::string& t) {
  std::vector<size_t> starts{0};
  for (size_t i = 0; i < t.size(); ++i) {
    if (t[i] == '\n') { starts.push_back(i + 1); }
  }
  return starts;
}

std::string snippetAt(const std::string& text,
                      const std::vector<size_t>& starts, int line) {
  if (line <= 0 || static_cast<size_t>(line) > starts.size()) { return ""; }
  const size_t a = starts[static_cast<size_t>(line - 1)];
  const size_t nl = text.find('\n', a);
  return trimSnippet(text, a, nl == std::string::npos ? text.size() : nl);
}

using LineCache = std::unordered_map<const std::string*, std::vector<size_t>>;

std::string snippetFor(const PreparedInputs& prep, LineCache& cache,
                       const std::string& file, int line) {
  const std::string* text = textFor(prep, file);
  if (text == nullptr) { return ""; }
  auto it = cache.find(text);
  if (it == cache.end()) {
    it = cache.emplace(text, lineStartsOf(*text)).first;
  }
  return snippetAt(*text, it->second, line);
}
}  // namespace

// 진단 파일 경로를 원본 경로로 되돌리고 문제가 난 줄 원문을 붙인다.
// 파일마다 줄 시작 위치를 한 번만 만들어, 진단이 많아도 선형에 머문다.
void enrichDiagnostics(const PreparedInputs& prep, ExtractResult& res) {
  LineCache cache;
  for (Diagnostic& d : res.diagnostics) {
    const std::string mapped =
        d.file.empty() ? std::string() : mapToOriginal(prep, d.file);
    if (!mapped.empty()) { d.file = mapped; }
    if (d.snippet.empty() && d.line > 0) {
      d.snippet = snippetFor(prep, cache, d.file, d.line);
    }
  }
}
}  // namespace pipeline
}  // namespace vpe
