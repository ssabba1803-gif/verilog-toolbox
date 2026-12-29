#pragma once
#include "types/DemuxTypes.h"

namespace apb_demux {
namespace vdetail {

// 결과에 오류 한 건을 추가하고 해당 행의 오류 수·메모를 갱신한다.
void addRowError(DemuxResult& res, int rowIndex, const QString& column,
                 const QString& message, const QString& note,
                 const QString& cause, const QString& action);

// 한 행의 SubTop/Algorithm/BASE/END 형식·범위·BASE>END를 검사한다.
void checkRowFields(DemuxResult& res, int rowIndex);

// 원본 행 -> Row 기본 값(원문·Define 이름) 채우기.
Row makeRow(const RawRow& raw);

}  // namespace vdetail
}  // namespace apb_demux
