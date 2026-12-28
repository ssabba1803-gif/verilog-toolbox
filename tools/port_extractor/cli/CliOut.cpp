#include "CliOptions.h"
#include <cctype>
#include <filesystem>
#include <string>
#include "file_guard/PathUtil.h"

namespace {
bool endsWithXlsx(const std::string& path) {
  if (path.size() < 5) { return false; }
  std::string ext = path.substr(path.size() - 5);
  for (char& c : ext) {
    c = static_cast<char>(
        std::tolower(static_cast<unsigned char>(c)));
  }
  return ext == ".xlsx";
}
}  // namespace

// --out DIR 이면 저장 폴더만, --out FILE.xlsx 이면 폴더와 파일명을 지정한다.
void applyCliOut(vpe::ExtractConfig& cfg, const std::string& path) {
  if (path.empty()) { return; }
  if (!endsWithXlsx(path)) {
    cfg.outputDir = path;
    return;
  }
  const std::filesystem::path p = vpe::pathFromUtf8(path);
  cfg.outputDir = vpe::pathToUtf8(p.parent_path());
  cfg.outputName = vpe::pathToUtf8(p.stem());
}
