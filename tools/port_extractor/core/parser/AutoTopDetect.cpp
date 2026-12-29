#include "AutoTopDetect.h"
#include <algorithm>
#include <filesystem>
#include <string>
#include <vector>
#include "AutoTopDetectInternal.h"
#include "../file_guard/PathUtil.h"
#include "../file_guard/TextFile.h"

namespace vpe {

std::vector<std::string> findAutoTopCandidates(const std::string& inputFile,
                                               const std::string& moduleName) {
  std::vector<std::string> out;
  if (inputFile.empty() || moduleName.empty()) { return out; }
  const std::filesystem::path dir =
      pathFromUtf8(inputFile).parent_path();
  std::error_code ec;
  std::filesystem::directory_iterator it(dir, ec);
  if (ec) { return out; }
  for (const auto& e : it) {
    if (!e.is_regular_file(ec)) { continue; }
    const std::string p = pathToUtf8(e.path());
    if (!autotop::isVerilogName(p)) { continue; }
    if (pathKey(p) == pathKey(inputFile)) { continue; }
    std::string text;
    if (!readAllBytes(p, text)) { continue; }
    if (text.size() > 4u * 1024u * 1024u) { continue; }
    const autotop::ScanResult r =
        autotop::scanModuleUse(text, moduleName);
    if (r.defines || !r.instantiates) { continue; }
    out.push_back(p);
  }
  std::sort(out.begin(), out.end(),
            [](const std::string& a, const std::string& b) {
              const bool ta = autotop::hasTopHint(a);
              const bool tb = autotop::hasTopHint(b);
              if (ta != tb) { return ta; }
              return a < b;
            });
  return out;
}

}  // namespace vpe
