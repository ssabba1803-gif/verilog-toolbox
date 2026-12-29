#pragma once
#include <QString>
#include "verify/VerifyTypes.h"

namespace top::verify {

// 사람이 읽는 L1 검증 보고서(TXT).
QString verifyReportText(const VerifyResult& r);

// 기계가 읽기 좋은 CSV(헤더 + 행).
QString verifyReportCsv(const VerifyResult& r);

}  // namespace top::verify
