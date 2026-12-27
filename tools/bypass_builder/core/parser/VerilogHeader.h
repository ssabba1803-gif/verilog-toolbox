#pragma once
#include <QString>
#include "types/BypassTypes.h"

namespace bypass {

// .v 원문에서 모듈 헤더의 파라미터·포트 선언 블록을 뽑는다.
// ANSI 방식은 원문 그대로, 1995 방식은 포트 순서대로 ANSI 선언 줄을 만든다.
// 실패하면 error에 원인 한 줄을 담고 false.
bool extractVerilogHeader(const QString& source, const QString& moduleName,
                          const QVector<BypassPort>& ports,
                          QString& paramText, QString& portText,
                          QString& error);

// 주석(//, /* */)과 문자열을 공백으로 바꿔 위치를 유지한 사본을 만든다.
QString maskVerilog(const QString& source);

// 1995 비-ANSI 포트 목록을 포트 순서대로 ANSI 선언 줄로 바꾼다.
bool buildLegacyPortList(const QString& masked, const QString& raw,
                         int bodyStart, const QVector<BypassPort>& ports,
                         QString& portText, QString& error);

}  // namespace bypass
