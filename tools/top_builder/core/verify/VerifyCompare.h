#pragma once
#include <QSet>
#include <QString>
#include "verify/ActualExtract.h"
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

namespace top::verify {
namespace cmpdetail {

QString expectedBitText(const ExpPort& e, int b);
QString actualBitText(const ConnBit& b);
QString expectedRangeText(const ExpPort& e, int lo, int hi);
QString actualRangeText(const ActualPort& ap, int lo, int hi);
VerifyRow baseRow(const ExpPort& e);
Status bitStatus(const ExpPort& e, const ConnBit& ab, int b);
QString passToken(const ExpPort& e, int b);
QString failMessage(Status st, const ExpPort& e, const ActualPort& ap,
                    int b);
void comparePort(const ExpPort& e, const ActualPort* ap, VerifyResult& res);

int expectedBitsOfInstance(const ExpectedTable& exp, const QString& inst);
const ActualPort* findPort(const ActualInstance& ai, const QString& name);
void addInstanceRow(VerifyResult& res, const QString& inst,
                    const QString& moduleName, const QString& message,
                    const QString& expected, const QString& actual,
                    int bits);
void addExtraPorts(const ExpectedTable& exp, const ActualInstance& ai,
                   VerifyResult& res);

}  // namespace cmpdetail
}  // namespace top::verify

namespace top::verify {

// 사람이 읽는 L1 검증 보고서(TXT).
QString verifyReportText(const VerifyResult& r);

// 기계가 읽기 좋은 CSV(헤더 + 행).
QString verifyReportCsv(const VerifyResult& r);

}  // namespace top::verify
