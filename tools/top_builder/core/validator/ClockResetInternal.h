#pragma once
#include <QMap>
#include <QString>
#include <QVector>
#include "types/LintWarning.h"
#include "types/TopModel.h"

namespace top {

void addLintWarning(QVector<LintWarning>& out, const ModuleSource& m,
                    int excelRow, const QString& signal,
                    const QString& message, const QString& hint);

void checkLintMixed(const ModuleSource& m, const QMap<QString, int>& nets,
                    const QString& kind, QVector<LintWarning>& out);

}  // namespace top
