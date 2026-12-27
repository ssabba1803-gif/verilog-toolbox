#pragma once
#include "../types/ResultTypes.h"
#include "../types/ScanConfig.h"

namespace hv {

// Folder-wide syntax check: all .v/.sv including unconnected files.
SyntaxReport runFolderSyntaxCheck(const ScanConfig& cfg);

}  // namespace hv
