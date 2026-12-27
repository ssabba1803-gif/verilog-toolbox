#pragma once
#include <QVector>
#include "types/NetInfo.h"
#include "types/TopError.h"

namespace top {
namespace netdetail {

// 한 사용처가 실제로 연결하는 비트 범위(닫힌 구간).
struct UseSpan {
  int lo = 0;
  int hi = 0;
};

// use가 연결하는 비트 범위. 비슬라이스(정수 폭)는 [0, 폭-1].
UseSpan spanOf(const NetUse& use);

// 범위 s가 덮는 비트를 cov(0/1)에 표시한다.
void markSpan(const UseSpan& s, QVector<char>& cov);

// cov에서 0인 비트를 범위별로 모아 "[7:4], [2]" 같은 문장으로 만든다.
QString missingText(const QVector<char>& cov);

// 오류 문장에 쓰는 사용처 표기: 인스턴스 이름(없으면 파일명) + 행.
QString useRef(const NetUse& use);

// 드라이버(output)끼리 겹치는 비트가 있으면 오류를 추가한다.
void checkDriverOverlap(const NetInfo& net, const QVector<UseSpan>& spans,
                        const QVector<int>& drivers,
                        QVector<SourceError>& errors);

// Top Type별로 비어 있는 드라이버/로드 비트를 검사한다.
void checkBitCoverage(const NetInfo& net, const QVector<char>& drv,
                      const QVector<char>& load,
                      QVector<SourceError>& errors);

}  // namespace netdetail
}  // namespace top
