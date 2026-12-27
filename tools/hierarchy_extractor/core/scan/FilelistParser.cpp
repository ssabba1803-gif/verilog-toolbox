#include "FilelistParser.h"
#include "FilelistLines.h"
#include "FilelistParserInternal.h"
#include "PathUtil.h"
#include <fstream>
#include <sstream>

namespace hv {
namespace {

using namespace detail;

bool parseFilelistDepth(const std::string& path, FilelistData& out,
                        std::string& err, int depth);

bool processTokens(const std::vector<std::string>& t, size_t i,
                   const fs::path& base, FilelistData& out,
                   std::string& err, int depth) {
  if (i >= t.size()) { return true; }
  const std::string tok = t[i];
  const std::string next = (i + 1 < t.size()) ? t[i + 1] : "";
  const bool isD = tok == "-D";
  const bool isNested = tok == "-f" || tok == "-F";
  const bool cont = i + 1 < t.size();
  if (isD && cont) {
    filelistAddDefineText(next, out);
    return processTokens(t, i + 2, base, out, err, depth);
  }
  if (isD) { return filelistFail(err, "-D 뒤에 매크로 이름이 없습니다."); }
  if (tok.rfind("-D", 0) == 0 && tok.size() > 2) {
    filelistAddDefineText(tok.substr(2), out);
    return processTokens(t, i + 1, base, out, err, depth);
  }
  if (tok.rfind("+incdir+", 0) == 0) {
    filelistAddIncdirs(tok.substr(8), base, out);
    return processTokens(t, i + 1, base, out, err, depth);
  }
  if (tok.rfind("+define+", 0) == 0) {
    filelistAddDefineList(tok.substr(8), out);
    return processTokens(t, i + 1, base, out, err, depth);
  }
  if (isNested) {
    const std::string child = filelistResolveFrom(base, next);
    const bool ok = cont && parseFilelistDepth(child, out, err, depth + 1);
    return ok ? processTokens(t, i + 2, base, out, err, depth)
              : filelistFail(err, "하위 .f 파일을 읽지 못했습니다: " + tok);
  }
  if (tok.empty() || tok[0] == '+' || tok[0] == '-') {
    return processTokens(t, i + 1, base, out, err, depth);
  }
  out.files.push_back(filelistResolveFrom(base, tok));
  return processTokens(t, i + 1, base, out, err, depth);
}

bool parseFilelistDepth(const std::string& path, FilelistData& out,
                        std::string& err, int depth) {
  if (depth > 8) { return filelistFail(err, ".f 파일 중첩이 너무 깊습니다(최대 8단계)."); }
  std::ifstream in(pathFromUtf8(path));
  if (!in) { return filelistFail(err, ".f 파일을 열 수 없습니다: " + path); }
  std::string raw((std::istreambuf_iterator<char>(in)), {});
  std::istringstream ss(stripFilelistComments(raw));
  const fs::path base = pathFromUtf8(path).parent_path();
  std::string line;
  bool ok = true;
  while (ok && std::getline(ss, line)) {
    ok = processTokens(splitFilelistTokens(line), 0, base, out, err, depth);
  }
  return ok;
}

}  // namespace

bool parseFilelist(const std::string& path, FilelistData& out,
                   std::string& err) {
  return parseFilelistDepth(normalizeAbs(path), out, err, 0);
}

}  // namespace hv
