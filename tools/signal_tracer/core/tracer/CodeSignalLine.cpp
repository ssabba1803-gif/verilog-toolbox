#include "CodeSignalInternal.h"
#include <utility>

namespace sig {
namespace codeidx {

bool identStart(unsigned char c) {
  return (c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z') || c == '_' ||
         c == '$';
}

bool identBody(unsigned char c) {
  return identStart(c) || (c >= '0' && c <= '9');
}

void addPlain(std::vector<CodeSeg>& segs, const std::string& text) {
  if (text.empty()) { return; }
  if (!segs.empty() && segs.back().signal.empty()) {
    segs.back().text += text;
    return;
  }
  CodeSeg seg;
  seg.text = text;
  segs.push_back(std::move(seg));
}

namespace {
void markIdent(CodeLine& line, const std::string& tok,
               const std::unordered_set<std::string>& index) {
  if (index.count(tok) == 0) {
    addPlain(line.segs, tok);
    return;
  }
  CodeSeg seg;
  seg.text = tok;
  seg.signal = tok;
  line.segs.push_back(std::move(seg));
}
}  // namespace

CodeLine scanLine(const std::string& raw, int number, int maxCols,
                  const std::unordered_set<std::string>& index) {
  CodeLine line;
  line.number = number;
  std::string text = raw;
  if (!text.empty() && text.back() == '\r') { text.pop_back(); }
  if (maxCols > 0 && text.size() > static_cast<size_t>(maxCols)) {
    text.resize(static_cast<size_t>(maxCols));
    line.truncated = true;
  }
  size_t i = 0;
  while (i < text.size()) {
    if (identStart(static_cast<unsigned char>(text[i]))) {
      size_t j = i + 1;
      while (j < text.size() &&
             identBody(static_cast<unsigned char>(text[j]))) {
        ++j;
      }
      markIdent(line, text.substr(i, j - i), index);
      i = j;
      continue;
    }
    size_t j = i + 1;
    while (j < text.size() &&
           !identStart(static_cast<unsigned char>(text[j]))) {
      ++j;
    }
    addPlain(line.segs, text.substr(i, j - i));
    i = j;
  }
  if (line.truncated) { addPlain(line.segs, "\xE2\x80\xA6"); }
  if (line.segs.empty()) { line.segs.push_back(CodeSeg()); }
  return line;
}

}  // namespace codeidx
}  // namespace sig
