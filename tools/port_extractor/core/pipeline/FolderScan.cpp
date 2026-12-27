#include "FolderScan.h"
#include <algorithm>
#include <cctype>
#include <filesystem>
#include <string>
#include "file_guard/PathUtil.h"

namespace vpe {
namespace fs = std::filesystem;
namespace {
constexpr size_t kMaxEntries = 2000;

std::string lowerCopy(std::string s) {
  for (char& c : s) {
    c = static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
  }
  return s;
}

bool hasHiddenPart(const fs::path& rel) {
  for (const fs::path& part : rel) {
    const std::string name = pathToUtf8(part);
    if (!name.empty() && name[0] == '.') { return true; }
  }
  return false;
}

void fillEntry(const fs::path& root, const fs::path& abs, FolderEntry& e) {
  const fs::path rel = abs.lexically_relative(root);
  const fs::path shown = rel.empty() ? abs.filename() : rel;
  e.path = pathToUtf8(abs);
  e.name = pathToUtf8(abs.filename());
  e.relPath = pathToUtf8(shown);
  e.ext = lowerCopy(pathToUtf8(abs.extension()));
  e.recognized = e.ext == ".v" || e.ext == ".sv";
  if (e.recognized) { return; }
  e.reason = e.ext.empty() ? "확장자 없음"
                           : "Verilog(.v/.sv) 아님 (" + e.ext + ")";
}
}  // namespace

bool isVerilogSourceName(const std::string& fileName) {
  const std::string ext =
      lowerCopy(pathToUtf8(pathFromUtf8(fileName).extension()));
  return ext == ".v" || ext == ".sv";
}

FolderScan scanVerilogFolder(const std::string& folder) {
  FolderScan out;
  std::error_code ec;
  const fs::path root = fs::absolute(pathFromUtf8(folder), ec);
  if (ec || !fs::is_directory(root, ec)) {
    out.error = "폴더를 찾을 수 없습니다: " + folder;
    return out;
  }
  fs::recursive_directory_iterator it(
      root, fs::directory_options::skip_permission_denied, ec);
  const fs::recursive_directory_iterator end;
  for (; !ec && it != end; it.increment(ec)) {
    std::error_code fec;
    if (!it->is_regular_file(fec)) { continue; }
    if (hasHiddenPart(it->path().lexically_relative(root))) { continue; }
    if (out.entries.size() >= kMaxEntries) { break; }
    FolderEntry e;
    fillEntry(root, it->path(), e);
    if (e.recognized) { ++out.recognized; } else { ++out.ignored; }
    out.entries.push_back(e);
  }
  if (ec) {
    out.error = "폴더를 읽는 중 오류: " + ec.message();
    return out;
  }
  std::sort(out.entries.begin(), out.entries.end(),
            [](const FolderEntry& a, const FolderEntry& b) {
              if (a.recognized != b.recognized) { return a.recognized; }
              return lowerCopy(a.relPath) < lowerCopy(b.relPath);
            });
  out.ok = true;
  return out;
}
}  // namespace vpe
