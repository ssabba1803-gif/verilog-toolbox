#pragma once
#include <map>
#include <string>
#include <vector>
#include "IncludeScanner.h"
#include "../types/Diagnostic.h"

namespace vpe {
struct PreparedInputs;

void addPrepareError(PreparedInputs& p, const std::string& file,
    const std::string& code, const std::string& msg,
    const std::string& hint);
void collectAutoDefines(PreparedInputs& p, const std::string& primaryText,
    const std::map<std::string, std::string>& headerTexts);
void addMissingIncludeDiagnostics(PreparedInputs& p,
    const std::vector<IncludeRef>& missing);
int writeIncludeStubs(const std::string& stubDir,
    const std::vector<IncludeRef>& missing);
}  // namespace vpe
