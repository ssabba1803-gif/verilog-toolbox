#pragma once
#include <QString>
#include <QStringList>

namespace stub {

// module 앞에 있던 `define/`timescale/`include/`default_nettype 줄을 모은다.
// (매크로 폭·`include 를 그대로 이어받아 스텁이 단독으로 컴파일되게 한다.)
QStringList directivePreamble(const QString& original, int endPos);
// 문자열 맨 앞의 연속된 [..] 차원을 잘라 range로 돌려주고 rest를 남긴다.
// 다차원 packed 배열("[3:0][7:0] d")도 모두 꺼낸다.
QString takeRangePrefix(const QString& text, QString& rest);

}  // namespace stub
