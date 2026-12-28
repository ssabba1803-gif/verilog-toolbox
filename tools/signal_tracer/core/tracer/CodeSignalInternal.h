#pragma once
#include <string>
#include <unordered_set>
#include "CodeSignalIndex.h"

namespace sig {
namespace codeidx {
bool identStart(unsigned char c);
bool identBody(unsigned char c);
void addPlain(std::vector<CodeSeg>& segs, const std::string& text);
CodeLine scanLine(const std::string& raw, int number, int maxCols,
                  const std::unordered_set<std::string>& index);
}  // namespace codeidx
}  // namespace sig
