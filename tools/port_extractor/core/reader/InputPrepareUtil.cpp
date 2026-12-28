#include "InputPrepareUtil.h"
#include <cctype>
#include <filesystem>
#include "../file_guard/PathUtil.h"
#include "../file_guard/TextFile.h"
#include "InputPrepareDiag.h"
#include "InputPreparer.h"
#include "InputStage.h"
#include "../file_guard/TimeStamp.h"

namespace vpe {
namespace {
std::string lowerExt(const std::string& path) {
  std::string ext = pathToUtf8(pathFromUtf8(path).extension());
  for (char& c : ext) {
    c = static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
  }
  return ext;
}

std::string safeFileName(const std::string& input, int idx) {
  const std::string base = pathToUtf8(pathFromUtf8(input).filename());
  if (asciiPath(base)) { return base; }
  return "src" + std::to_string(idx) + ".v";
}
}  // namespace

bool validateInputConfig(const ExtractConfig& cfg, PreparedInputs& p,
                         std::string& input) {
  if (cfg.inputFiles.empty()) {
    addPrepareError(p, "", "vpe-input", "Verilog 파일(.v) 하나를 선택하세요",
                    "[파일 선택]으로 .v 파일을 고르세요.");
    return false;
  }
  if (cfg.inputFiles.size() != 1) {
    addPrepareError(p, cfg.inputFiles[0], "vpe-input",
                    "단일 Verilog 파일(.v) 하나만 지정하세요",
                    "여러 파일은 [폴더 열기]의 폴더 일괄 추출을 사용하세요.");
    return false;
  }
  input = cfg.inputFiles[0];
  const std::string ext = lowerExt(input);
  if (ext == ".v" || (ext == ".sv" && cfg.allowSvExtension)) { return true; }
  addPrepareError(p, input, "vpe-ext",
      "Verilog(.v) 단일 파일만 지원합니다 (확장자: " +
          (ext.empty() ? std::string("(없음)") : ext) + ")",
      ".v 또는 .sv 파일을 선택하고, 헤더(.vh/.svh)는 같은 폴더에 두세요.");
  return false;
}

void writeConvertedInput(PreparedInputs& p, const std::string& input,
                         const std::string& text) {
  const std::string copy = p.tempDir + "/utf8/0_" + safeFileName(input, 0);
  if (!writeAllBytes(copy, text)) {
    addPrepareError(p, input, "vpe-temp",
        "UTF-8 임시 파일을 쓰지 못했습니다: " + copy,
        "임시 폴더의 쓰기 권한과 남은 공간을 확인하세요.");
    return;
  }
  p.utf8Files.push_back(copy);
  p.utf8ToOriginal[copy] = input;
}

bool ensureTempDir(PreparedInputs& p, const std::string& input,
                   const std::string& tempRoot) {
  std::error_code ec;
  std::filesystem::create_directories(pathFromUtf8(tempRoot), ec);
  std::string base = tempRoot;
  if (!asciiPath(base)) { base = asciiTempBase(tempRoot); }
  if (base.empty() || !asciiPath(base)) {
    addPrepareError(p, input, "vpe-temp",
        "Windows 임시 폴더 경로에 한글이 있어 분석용 임시 폴더를 만들지 "
        "못했습니다",
        "Windows TEMP를 C:\\Temp 같은 영문 경로로 바꾸거나 파일을 영문 "
        "폴더로 옮겨 다시 시도하세요.");
    return false;
  }
  p.tempDir = makeUniqueTempDir(base);
  if (!p.tempDir.empty()) { return true; }
  addPrepareError(p, input, "vpe-temp",
      "임시 작업 폴더를 만들지 못했습니다: " + base,
      "임시 폴더의 쓰기 권한과 남은 공간을 확인하세요.");
  return false;
}
}  // namespace vpe
