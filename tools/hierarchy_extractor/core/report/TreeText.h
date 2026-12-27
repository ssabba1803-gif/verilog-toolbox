#pragma once
#include <string>
#include "../types/ResultTypes.h"

namespace hv {

std::string treeLine(const HierarchyNode& node);
std::string buildTreeText(const HierarchyResult& result);

}  // namespace hv
