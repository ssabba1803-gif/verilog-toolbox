#pragma once
#include <QString>
#include <QVariantMap>
#include "verify/VerifyTypes.h"

namespace verifyui {

bool matchesFilter(const top::verify::VerifyRow& row, const QString& f);
QVariantMap rowMap(const top::verify::VerifyRow& row);
QString summaryLine(const top::verify::VerifyResult& v);

}  // namespace verifyui
