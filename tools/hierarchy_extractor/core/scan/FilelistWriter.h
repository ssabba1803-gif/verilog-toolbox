#pragma once
#include <string>
#include "../types/ResultTypes.h"

namespace hv {

// .f containing only source files reachable from the selected top, plus
// +incdir+ lines for folders of headers that were actually included.
std::string buildUsedFilelist(const HierarchyResult& result);

}  // namespace hv
