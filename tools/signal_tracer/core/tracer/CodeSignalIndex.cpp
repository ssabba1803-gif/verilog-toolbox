#include "CodeSignalIndex.h"
#include "CodeSignalInternal.h"

namespace sig {
namespace {
int restLines(const std::string& text, size_t pos) {
  int n = 0;
  bool tail = false;
  for (size_t i = pos; i < text.size(); ++i) {
    if (text[i] == '\n') { ++n; tail = false; }
    else { tail = true; }
  }
  return n + (tail ? 1 : 0);
}
}  // namespace

bool isSignalName(const std::string& token,
                  const std::vector<std::string>& signalNames) {
  for (const std::string& s : signalNames) {
    if (s == token) { return true; }
  }
  return false;
}

CodeView buildCodeView(const std::string& text,
                       const std::vector<std::string>& signalNames,
                       int maxLines, int maxCols) {
  const std::unordered_set<std::string> index(signalNames.begin(),
                                              signalNames.end());
  CodeView view;
  size_t pos = 0;
  int number = 0;
  while (pos < text.size()) {
    const size_t nl = text.find('\n', pos);
    const size_t end = nl == std::string::npos ? text.size() : nl;
    number += 1;
    view.totalLines = number;
    if (maxLines > 0 && number > maxLines) {
      view.truncated = true;
      view.totalLines = number - 1 + restLines(text, pos);
      break;
    }
    view.lines.push_back(codeidx::scanLine(text.substr(pos, end - pos),
                                           number, maxCols, index));
    if (nl == std::string::npos) { break; }
    pos = nl + 1;
  }
  return view;
}

}  // namespace sig
