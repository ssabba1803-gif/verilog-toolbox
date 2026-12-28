#include "StageCopy.h"
#ifdef _WIN32
#include <filesystem>

namespace vpe {
namespace win {
void copyNested(const std::string& origDir, const std::string& dstDir,
                const std::map<std::string, std::string>& texts,
                StageOutput& out) {
  const std::string prefix = lowerAscii(origDir) + "/";
  for (const auto& kv : texts) {
    const std::string low = lowerAscii(kv.first);
    if (low.compare(0, prefix.size(), prefix) != 0) { continue; }
    const std::string rel = kv.first.substr(prefix.size());
    if (rel.find('/') == std::string::npos || !asciiBytes(rel)) { continue; }
    copyOne(kv.first, dstDir + "/" + rel, texts, out);
  }
}
}  // namespace win
}  // namespace vpe
#endif
