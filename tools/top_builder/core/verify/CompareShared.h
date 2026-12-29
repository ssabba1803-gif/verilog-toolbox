#pragma once
#include "verify/VerifyCompare.h"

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
