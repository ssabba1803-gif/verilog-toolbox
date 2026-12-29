#include "MacroScan.h"
#include <cctype>
#include <string>
#include <vector>
#include "SourceSanitizer.h"
#include "../types/Diagnostic.h"
#include "../validator/DiagnosticMapper.h"

namespace vpe {
namespace {

bool isIdentChar(char c) {
  const unsigned char u = static_cast<unsigned char>(c);
  return std::isalnum(u) || c == '_' || c == '$';
}

bool looksLikeIncludeGuard(const std::string& name) {
  const std::string tail = "_H";
  if (name.size() < 3) { return false; }
  return name.compare(name.size() - 2, 2, tail) == 0 ||
         name.compare(name.size() - 3, 3, "_VH") == 0 ||
         name.compare(name.size() - 4, 4, "_SVH") == 0 ||
         (name.size() >= 4 && name.compare(name.size() - 4, 4, "_H_") == 0);
}

std::string directiveWord(const std::string& line, std::string& macro) {
  macro.clear();
  size_t i = 0;
  while (i < line.size() && std::isspace(static_cast<unsigned char>(
             line[i]))) {
    ++i;
  }
  if (i >= line.size() || line[i] != '`') { return std::string(); }
  ++i;
  std::string word;
  while (i < line.size() &&
         std::isalpha(static_cast<unsigned char>(line[i]))) {
    word += line[i];
    ++i;
  }
  if (word != "ifdef" && word != "ifndef" && word != "elsif") {
    return std::string();
  }
  while (i < line.size() &&
         std::isspace(static_cast<unsigned char>(line[i]))) {
    ++i;
  }
  while (i < line.size() && isIdentChar(line[i])) {
    macro += line[i];
    ++i;
  }
  return word;
}

}  // namespace

void addMacroDirectiveWarnings(const std::string& filePath,
                               const std::string& text,
                               std::vector<Diagnostic>& out) {
  const std::string clean = sanitizeSource(text);
  size_t pos = 0;
  int lineNo = 0;
  bool firstDirective = true;
  while (pos <= clean.size()) {
    const size_t nl = clean.find('\n', pos);
    const std::string line = clean.substr(
        pos, nl == std::string::npos ? std::string::npos : nl - pos);
    ++lineNo;
    std::string macro;
    const std::string word = directiveWord(line, macro);
    const bool isDir = !word.empty();
    const bool guard = isDir && firstDirective && word == "ifndef" &&
                       looksLikeIncludeGuard(macro);
    if (isDir) { firstDirective = false; }
    const bool skip = !isDir || guard || macro.empty() || macro == "USE_FPGA";
    if (!skip) {
      Diagnostic d = makeDiag(Severity::Warning, "매크로 점검", filePath,
                              lineNo, 0,
          "`" + word + " " + macro + " — USE_FPGA 외 매크로 분기입니다. "
          "수동 확인이 필요합니다",
          "이 매크로가 켜지고 꺼질 때의 포트와 연결을 직접 확인하세요");
      d.code = "vpe-macro";
      out.push_back(d);
    }
    if (nl == std::string::npos) { break; }
    pos = nl + 1;
  }
}

void addMacroWarnings(const PreparedInputs& prep,
                      std::vector<Diagnostic>& out) {
  for (const SourceText& st : prep.sources) {
    addMacroDirectiveWarnings(st.path, st.text, out);
  }
}

}  // namespace vpe
