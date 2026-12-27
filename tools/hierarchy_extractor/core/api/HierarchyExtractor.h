#pragma once
#include "../types/ResultTypes.h"
#include "../types/ScanConfig.h"

namespace hv {

// Scan -> slang elaboration -> hierarchy nodes / diagnostics / unconnected.
HierarchyResult extractHierarchy(const ScanConfig& cfg);

}  // namespace hv
