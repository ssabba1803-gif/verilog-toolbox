#include <string>
#include "../file_guard/PathUtil.h"
#include "PipelineInternal.h"

namespace vpe {
namespace pipeline {
namespace {
std::string trimSnippet(const std::string& s) {
  size_t a = 0;
  size_t b = s.size();
  while (a < b && (s[a] == ' ' || s[a] == '\t' || s[a] == '\r')) { ++a; }
  while (b > a && (s[b - 1] == ' ' || s[b - 1] == '\t' || s[b - 1] == '\r')) {
    --b;
  }
  std::string out = s.substr(a, b - a);
  if (out.size() <= 100) { return out; }
  size_t cut = 100;
  while (cut > 0 && (static_cast<unsigned char>(out[cut]) & 0xC0) == 0x80) {
    --cut;
  }
  out.resize(cut);
  return out + "...";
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

std::string snippetAt(const PreparedInputs& prep, const std::string& file,
                      int line) {
  if (line <= 0) { return ""; }
  const std::string* text = textFor(prep, file);
  if (text == nullptr) { return ""; }
  int cur = 1;
  size_t start = 0;
  for (size_t i = 0; i <= text->size(); ++i) {
    if (i < text->size() && (*text)[i] != '\n') { continue; }
    if (cur == line) { return trimSnippet(text->substr(start, i - start)); }
    ++cur;
    start = i + 1;
  }
  return "";
}
}  // namespace

// 진단 파일 경로를 원본 경로로 되돌리고 문제가 난 줄 원문을 붙인다.
void enrichDiagnostics(const PreparedInputs& prep, ExtractResult& res) {
  for (Diagnostic& d : res.diagnostics) {
    const std::string mapped =
        d.file.empty() ? std::string() : mapToOriginal(prep, d.file);
    if (!mapped.empty()) { d.file = mapped; }
    if (d.snippet.empty() && d.line > 0) {
      d.snippet = snippetAt(prep, d.file, d.line);
    }
  }
}
}  // namespace pipeline
}  // namespace vpe
