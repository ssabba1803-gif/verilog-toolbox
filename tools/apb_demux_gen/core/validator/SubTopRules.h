#pragma once
#include "types/DemuxTypes.h"

namespace apb_demux {
namespace subrules {

// "A1A, A1B" -> 명시 대상, "ALL"/"*" -> all=true.
void parseSubTop(const QString& raw, bool& all, QStringList& targets);

// 행의 SubTop 원문(쉼표 다중/ALL)을 펼쳐 식별자 규칙을 검사한다.
void checkSubTopTokens(DemuxResult& res, int idx);

// SubTop 토큰 1개(예약 이름·예약어·식별자)를 검사한다.
bool checkSubTopToken(DemuxResult& res, int idx, const QString& token);

// 펼쳐진 모든 SubTop 이름의 대소문자 충돌(Windows 파일 이름) 검사.
void checkSubTopCase(DemuxResult& res);

// ALL 행만 있고 개별 SubTop이 하나도 없으면 오류.
void checkAllTargets(DemuxResult& res);

// res.subTops(개별)와 res.groups(ALL/다중 펼침 포함)를 만든다.
void buildExpandedGroups(DemuxResult& res);

// 이 SubTop에만 속한(ALL/다중 공통이 아닌) 슬레이브 행 인덱스.
QVector<int> uniqueRows(const DemuxResult& res, const QString& subTop);

}  // namespace subrules
}  // namespace apb_demux
