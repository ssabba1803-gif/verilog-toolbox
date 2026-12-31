#include "FilelistParser.h"
#include "FilelistLines.h"
#include "FilelistParserInternal.h"
#include "PathUtil.h"
#include <fstream>
#include <sstream>

namespace hv {
namespace {

using namespace detail;

constexpr size_t kMaxTokensPerLine = 200000;
constexpr std::streamoff kMaxFileBytes = 16 * 1024 * 1024;

bool parseFilelistDepth(const std::string& path, FilelistData& out,
                        std::string& err, int depth);

bool processTokens(const std::vector<std::string>& t, size_t i,
                   const fs::path& base, FilelistData& out,
                   std::string& err, int depth) {
  while (i < t.size()) {
    const std::string& tok = t[i];
    const bool cont = i + 1 < t.size();
    bool ok = true;
    size_t step = 1;
    if (tok == "-D" && !cont) {
      return filelistFail(err, "-D 뒤에 매크로 이름이 없습니다.");
    }
    if (tok == "-D") {
      filelistAddDefineText(t[i + 1], out);
      step = 2;
    } else if (tok.rfind("-D", 0) == 0 && tok.size() > 2) {
      filelistAddDefineText(tok.substr(2), out);
    } else if (tok.rfind("+incdir+", 0) == 0) {
      filelistAddIncdirs(tok.substr(8), base, out);
    } else if (tok.rfind("+define+", 0) == 0) {
      filelistAddDefineList(tok.substr(8), out);
    } else if (tok == "-f" || tok == "-F") {
      const std::string next = cont ? t[i + 1] : "";
      const std::string child = filelistResolveFrom(base, next);
      ok = cont && parseFilelistDepth(child, out, err, depth + 1);
      step = 2;
    } else if (tok.empty() || tok[0] == '+' || tok[0] == '-') {
    } else {
      out.files.push_back(filelistResolveFrom(base, tok));
    }
    if (!ok) {
      return filelistFail(err, "하위 .f 파일을 읽지 못했습니다: " + tok);
    }
    i += step;
  }
  return true;
}

bool parseFilelistDepth(const std::string& path, FilelistData& out,
                        std::string& err, int depth) {
  if (depth > 8) { return filelistFail(err, ".f 파일 중첩이 너무 깊습니다(최대 8단계)."); }
  std::ifstream in(pathFromUtf8(path));
  if (!in) { return filelistFail(err, ".f 파일을 열 수 없습니다: " + path); }
  in.seekg(0, std::ios::end);
  const std::streamoff size = in.tellg();
  if (size > kMaxFileBytes) {
    return filelistFail(err, ".f 파일이 너무 큽니다(최대 16MB): " + path);
  }
  in.seekg(0, std::ios::beg);
  std::string raw((std::istreambuf_iterator<char>(in)), {});
  std::istringstream ss(stripFilelistComments(raw));
  const fs::path base = pathFromUtf8(path).parent_path();
  std::string line;
  bool ok = true;
  std::vector<std::string> toks;
  while (ok && std::getline(ss, line)) {
    // 상한을 넘는 토큰은 벡터에 쌓기 전에 그 자리에서 중단한다.
    if (!splitFilelistTokens(line, kMaxTokensPerLine, toks)) {
      ok = filelistFail(err, ".f 토큰이 너무 많습니다(한 줄 최대 " +
                                 std::to_string(kMaxTokensPerLine) + "개).");
      break;
    }
    ok = processTokens(toks, 0, base, out, err, depth);
  }
  return ok;
}

}  // namespace

bool parseFilelist(const std::string& path, FilelistData& out,
                   std::string& err) {
  return parseFilelistDepth(normalizeAbs(path), out, err, 0);
}

}  // namespace hv
