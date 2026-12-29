#pragma once
#include <QString>
#include "verify/L2Verify.h"
#include "verify/Verify.h"

namespace top::verify::clidetail {

bool readTextFile(const QString& path, QString& out);
bool writeTextFile(const QString& path, const QString& text, QString& err);
QString l1SummaryLine(const VerifyResult& v);
QString cliReportText(bool csv, bool didL1, const VerifyResult& v,
                      const L2Result* l2);
bool handleCliReport(const QString& reportPath, bool didL1,
                     const VerifyResult& v, const L2Result* l2,
                     QString& err);

}  // namespace top::verify::clidetail
