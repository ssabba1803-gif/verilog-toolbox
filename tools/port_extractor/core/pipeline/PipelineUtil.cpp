#include <filesystem>
#include <map>
#include <string>
#include "../file_guard/PathUtil.h"
#include "../validator/DiagnosticMapper.h"
#include "PipelineInternal.h"

namespace vpe {
namespace pipeline {
std::string mapToOriginal(const PreparedInputs& prep,
                          const std::string& tempFile) {
  auto it = prep.utf8ToOriginal.find(tempFile);
  if (it != prep.utf8ToOriginal.end()) { return it->second; }
  // slang은 현재 폴더 기준 상대 경로를 주므로 정규화 키로 한 번 더 찾는다.
  const std::string key = pathKey(tempFile);
  for (const auto& kv : prep.utf8ToOriginal) {
    if (pathKey(kv.first) == key) { return kv.second; }
  }
  return tempFile;
}

const std::string* findSourceText(const PreparedInputs& prep,
                                  const std::string& origPath) {
  const std::string key = pathKey(origPath);
  for (const SourceText& st : prep.sources) {
    if (st.path == origPath || pathKey(st.path) == key) { return &st.text; }
  }
  const auto exact = prep.sourceByOrig.find(origPath);
  if (exact != prep.sourceByOrig.end()) { return &exact->second; }
  for (const auto& kv : prep.sourceByOrig) {
    if (pathKey(kv.first) == key) { return &kv.second; }
  }
  return nullptr;
}

std::vector<std::string> collectUsedDefines(
    const std::map<std::string, std::string>& defines,
    const PreparedInputs& prep) {
  std::vector<std::string> out;
  for (const auto& kv : defines) {
    for (const SourceText& st : prep.sources) {
      if (st.text.find(kv.first) == std::string::npos) { continue; }
      out.push_back(kv.first + "=" + kv.second);
      break;
    }
  }
  return out;
}

void addError(ExtractResult& res, const std::string& stage,
              const std::string& file, const std::string& msg,
              const std::string& hint, const std::string& code) {
  Diagnostic d = makeDiag(Severity::Error, stage, file, 0, 0, msg, hint);
  d.code = code;
  res.diagnostics.push_back(d);
}

bool hasErrors(const ExtractResult& res) {
  for (const Diagnostic& d : res.diagnostics) {
    if (d.severity == Severity::Error) { return true; }
  }
  return false;
}

void finishStatus(ExtractResult& res) {
  if (hasErrors(res)) { res.status = "error"; return; }
  for (const Diagnostic& d : res.diagnostics) {
    if (d.severity == Severity::Warning) { res.status = "warning"; return; }
  }
  res.status = "ok";
}
}  // namespace pipeline
}  // namespace vpe
