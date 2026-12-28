#include "StageCopy.h"
#ifdef _WIN32
#include <cctype>
#include <filesystem>
#include "../file_guard/PathUtil.h"
#include "../file_guard/TextFile.h"
#include "SourceReader.h"

namespace vpe {
namespace win {
namespace {
bool headerExt(const std::string& path) {
  std::string ext = pathToUtf8(pathFromUtf8(path).extension());
  for (char& c : ext) {
    c = static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
  }
  return ext == ".vh" || ext == ".svh" || ext == ".v" || ext == ".sv" ||
         ext == ".inc" || ext == ".h";
}

void copyTopDir(const std::string& origDir, const std::string& dstDir,
                const std::map<std::string, std::string>& texts,
                StageOutput& out) {
  std::error_code ec;
  std::filesystem::directory_iterator it(pathFromUtf8(origDir), ec);
  const std::filesystem::directory_iterator end;
  for (; !ec && it != end; it.increment(ec)) {
    std::error_code fec;
    if (!it->is_regular_file(fec)) { continue; }
    const std::string name = pathToUtf8(it->path().filename());
    if (!asciiBytes(name) || !headerExt(name)) { continue; }
    copyOne(pathToUtf8(it->path()), dstDir + "/" + name, texts, out);
  }
}
}  // namespace

std::string lowerAscii(std::string s) {
  for (char& c : s) {
    if (c >= 'A' && c <= 'Z') { c = static_cast<char>(c + 32); }
  }
  return s;
}

void copyOne(const std::string& orig, const std::string& dst,
             const std::map<std::string, std::string>& texts,
             StageOutput& out) {
  std::string body;
  const auto it = texts.find(orig);
  if (it != texts.end()) {
    body = it->second;
  } else {
    SourceText st = readSourceText(orig);
    if (!st.ok) { readAllBytes(orig, body); } else { body = st.text; }
  }
  if (!writeAllBytes(dst, body)) { return; }
  out.stagedToOrig[dst] = orig;
}

void buildStage(const std::string& stageRoot,
                const std::string& primaryOrig,
                const std::string& primaryText,
                const std::vector<std::string>& includeDirs,
                const std::map<std::string, std::string>& headerTexts,
                StageOutput& out) {
  const std::string srcPath = stageRoot + "/s/" +
      srcAsciiName(primaryOrig, 0);
  if (!writeAllBytes(srcPath, primaryText)) { return; }
  out.staged = true;
  out.srcFile = srcPath;
  out.stagedToOrig[srcPath] = primaryOrig;
  out.includeDirs.clear();
  int idx = 0;
  for (const std::string& d : includeDirs) {
    const std::string dst = stageRoot + "/i" + std::to_string(idx++);
    std::error_code ec;
    std::filesystem::create_directories(pathFromUtf8(dst), ec);
    copyTopDir(d, dst, headerTexts, out);
    copyNested(d, dst, headerTexts, out);
    out.includeDirs.push_back(dst);
  }
}
}  // namespace win
}  // namespace vpe
#endif
