#pragma once
#include <QSet>
#include <QString>
#include "verify/ActualTypes.h"
#include "verify/ExpectedTable.h"
#include "verify/VerifyTypes.h"

namespace top::verify {

void addRow(VerifyResult& res, const VerifyRow& row);
QString bitText(int hi, int lo);

// 기대 연결표와 실제 top.v 연결을 비트·행 단위로 대조한다.
void compareTop(const ExpectedTable& exp, const RawTop& raw,
                VerifyResult& res);

// 같은 Top 네트 비트의 다중 구동(MULTI)과 구동 없는 사용(UNDRIVEN).
void analyzeNetGraph(const RawTop& raw, const QSet<QString>& logicNets,
                     VerifyResult& res);

}  // namespace top::verify
