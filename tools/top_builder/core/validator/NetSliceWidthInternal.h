#pragma once
#include <QVector>
#include "types/NetInfo.h"
#include "types/TopError.h"

namespace top {
namespace netdetail {
namespace widthdetail {

// topType 불일치 검사. 문제가 있으면 true.
bool typeMismatch(const NetInfo& net, const NetUse& use,
                  QVector<SourceError>& errors);

// 슬라이스 사용처의 폭 검사(포트 폭 == 슬라이스 비트 수)와 span 갱신.
bool slicedUse(const NetInfo& net, const NetUse& use, int& spanHi,
               QVector<SourceError>& errors);

// 슬라이스와 섞인 비슬라이스 사용처: 정수 폭 확인·서로 같은 폭·span 갱신.
bool plainUse(const NetInfo& net, const NetUse& use, bool& havePlain,
              int& plainW, int& spanHi, QVector<SourceError>& errors);

}  // namespace widthdetail
}  // namespace netdetail
}  // namespace top
