#pragma once
#include "types/BypassTypes.h"

namespace bypass {
namespace ruledetail {

SourceError ruleErr(const Design& d, int row, const QString& cause,
                    const QString& action);

bool preadyName(const QString& name);

bool emitDirect(const Design& d, const BypassPort& out,
                const BypassPort& in, Rule& rule,
                QVector<SourceError>& errors);

bool emitConstant(const Design& d, const BypassPort& out,
                  const QString& spec, Rule& rule,
                  QVector<SourceError>& errors);

}  // namespace ruledetail
}  // namespace bypass
