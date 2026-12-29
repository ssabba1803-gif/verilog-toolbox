#pragma once
#include <QString>
#include "sim/SimRunner.h"

namespace apb {
namespace sim {

bool writeSimText(const QString& path, const QString& text);

void fillSimCounts(SimRunResult& res);

}  // namespace sim
}  // namespace apb
