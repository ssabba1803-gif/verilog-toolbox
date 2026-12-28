#include "InputPrepareDiag.h"
#include <set>
#include "../file_guard/PathUtil.h"
#include "../file_guard/TextFile.h"
#include "DefineScanner.h"
#include "IncludeSearch.h"
#include "InputPreparer.h"

namespace vpe {
void addPrepareError(PreparedInputs& p, const std::string& file,
    const std::string& code, const std::string& msg,
    const std::string& hint) {
  Diagnostic d;
  d.severity = Severity::Error;
  d.code = code;
  d.stage = "읽기";
  d.file = file;
  d.message = msg;
  d.fixHint = hint;
  p.diagnostics.push_back(d);
  p.ok = false;
}

void collectAutoDefines(PreparedInputs& p, const std::string& primaryText,
    const std::map<std::string, std::string>& headerTexts) {
  std::vector<std::string> texts;
  texts.push_back(primaryText);
  for (const auto& kv : headerTexts) { texts.push_back(kv.second); }
  for (const std::string& t : texts) {
    for (const DefineRef& d : scanDefines(t)) {
      if (p.defines.count(d.name) != 0 || p.autoDefines.count(d.name) != 0) {
        continue;
      }
      const std::optional<long long> v = literalDefineValue(d.value);
      p.autoDefines[d.name] = v.has_value() ? std::to_string(*v) : d.value;
    }
  }
}

void addMissingIncludeDiagnostics(PreparedInputs& p,
    const std::vector<IncludeRef>& missing) {
  std::set<std::string> seen;
  for (const IncludeRef& ref : missing) {
    const std::string key = ref.fromFile + "\x1f" + std::to_string(ref.line) +
        "\x1f" + ref.name;
    if (!seen.insert(key).second) { continue; }
    Diagnostic d;
    d.severity = Severity::Warning;
    d.code = "vpe-include-missing";
    d.stage = "include";
    d.file = ref.fromFile;
    d.line = ref.line;
    d.column = ref.column;
    d.message = "`include \"" + ref.name + "\" 헤더를 찾지 못했습니다";
    d.fixHint = "헤더 `" + ref.name + "`가 있는 폴더를 입력 파일과 같은 폴더"
        "(또는 inc/, include/)에 두세요 — 지금은 빈 헤더로 처리하고 포트는 "
        "계속 추출합니다";
    p.diagnostics.push_back(d);
  }
}

int writeIncludeStubs(const std::string& stubDir,
    const std::vector<IncludeRef>& missing) {
  std::set<std::string> written;
  int count = 0;
  for (const IncludeRef& ref : missing) {
    if (!safeIncludeName(ref.name)) { continue; }
    const std::string rel = normalizeIncludeName(ref.name);
    if (!written.insert(rel).second) { continue; }
    if (writeAllBytes(stubDir + "/" + rel, "")) { ++count; }
  }
  return count;
}
}  // namespace vpe
