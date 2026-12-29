#pragma once
#include <QVector>
#include "types/DemuxTypes.h"

namespace apb_demux {

// 원본 행 -> Row 해석·정적 검증(형식/범위/중복/겹침).
// res.rows, res.issues, res.groups, res.subTops를 채우고 ok를 돌려준다.
bool validateRows(const QVector<RawRow>& raw, DemuxResult& res);

}  // namespace apb_demux
