#include "InputPreparer.h"
#include <filesystem>
#include "../file_guard/PathUtil.h"
#include "../file_guard/TimeStamp.h"
#include "IncludeSearch.h"
#include "InputPrepareDiag.h"
#include "InputPrepareUtil.h"
#include "InputStage.h"

namespace vpe {
namespace fs = std::filesystem;
namespace {
bool needsUtf8Copy(EncodingKind kind) {
  return kind == EncodingKind::Cp949 || kind == EncodingKind::Utf8Bom;
}
}  // namespace

void cleanupPrepared(const PreparedInputs& prep) {
  if (prep.tempDir.empty()) { return; }
  std::error_code ec;
  fs::remove_all(pathFromUtf8(prep.tempDir), ec);
}

PreparedInputs prepareInputs(const ExtractConfig& cfg,
                             const std::string& tempRoot) {
  PreparedInputs p;
  p.defines = cfg.defines;
  std::string input;
  if (!validateInputConfig(cfg, p, input)) { return p; }
  SourceText st = readSourceText(input);
  if (!st.ok) {
    const bool enc = st.error.find("인코딩") != std::string::npos;
    const bool big = st.error.find("너무 큽니다") != std::string::npos;
    const std::string code = enc ? "vpe-encoding"
        : (big ? "vpe-file-too-large" : "vpe-file-open");
    const std::string hint = enc
        ? "메모장에서 UTF-8(또는 ANSI/CP949)로 저장한 뒤 다시 시도하세요."
        : (big ? "64 MiB 이하 파일만 열 수 있습니다. 큰 소스는 파일을 나눠 "
                 "다시 시도하세요."
               : "파일이 삭제·이동되지 않았는지, 열려 있지 않은지 "
                 "확인하세요.");
    addPrepareError(p, input, code, st.error, hint);
    return p;
  }
  p.sources.push_back(st);
  p.sourceByOrig[input] = st.text;
  IncludeResolution inc = resolveIncludes(input, st.text, cfg.extraIncludeDirs);
  p.includeDirs = inc.dirs;
  p.headerTexts = inc.headerTexts;
  for (const auto& kv : inc.headerTexts) {
    p.sourceByOrig[kv.first] = kv.second;
  }
  collectAutoDefines(p, st.text, inc.headerTexts);
  if (!inc.missing.empty()) { addMissingIncludeDiagnostics(p, inc.missing); }
  const bool encCopy = needsUtf8Copy(st.encoding);
  const bool stageNeeded = !asciiPath(input) || anyNonAscii(inc.dirs);
  const bool needTemp = encCopy || stageNeeded || !inc.missing.empty();
  if (needTemp && !ensureTempDir(p, input, tempRoot)) { return p; }
  if (!inc.missing.empty()) {
    const std::string stubDir = p.tempDir + "/stub";
    std::error_code ec;
    fs::create_directories(pathFromUtf8(stubDir), ec);
    writeIncludeStubs(stubDir, inc.missing);
    p.includeDirs.push_back(stubDir);
  }
  if (stageNeeded) {
    applyStage(p, input, st.text);
    return p;
  }
  if (!encCopy) {
    p.utf8Files.push_back(input);
    p.utf8ToOriginal[input] = input;
    return p;
  }
  writeConvertedInput(p, input, st.text);
  return p;
}
}  // namespace vpe
