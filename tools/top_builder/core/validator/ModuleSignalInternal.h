#pragma once
#include <QVector>
#include "types/TopError.h"
#include "types/TopModel.h"

namespace top {
namespace mscdetail {

void addSignalError(QVector<SourceError>& errors, const QString& file,
                    int row, const QString& cause, const QString& action);
void checkDuplicateSignals(const ModuleSource& m,
                           QVector<SourceError>& errors);
void checkSameModulePorts(const QVector<ModuleSource>& modules,
                          QVector<SourceError>& errors);

}  // namespace mscdetail
}  // namespace top
