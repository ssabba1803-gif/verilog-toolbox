#pragma once
#include <cstddef>
#include <string>
#include "SourceSnapshot.h"

namespace vpe {
namespace slangdetail {
namespace srcscan {
bool ident(char c);
std::string bracketsBetween(const std::string& text, size_t a, size_t b);
size_t declStop(const std::string& text, size_t from);
size_t exactName(const std::string& line, const std::string& name,
                 size_t column);
size_t lastDeclKeyword(const SourceSnapshot& snap, size_t before);
}  // namespace srcscan
}  // namespace slangdetail
}  // namespace vpe
