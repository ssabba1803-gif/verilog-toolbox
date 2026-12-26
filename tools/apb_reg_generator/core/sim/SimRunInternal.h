#pragma once
#include <QString>
#include <QStringList>
#include "sim/SimRunner.h"

namespace apb {
namespace sim {

bool writeSimText(const QString& path, const QString& text);

struct ProcOut {
  bool started = true;
  bool timedOut = false;
  bool ok = false;
  QString text;
};

ProcOut runSimTool(const QString& program, const QStringList& args,
                   const QString& workDir, int timeoutMs);

void fillSimCounts(SimRunResult& res);

}  // namespace sim
}  // namespace apb
