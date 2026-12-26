#pragma once
#include <QList>
#include <QSet>
#include <QString>
#include <QStringList>
#include "types/RtlDesign.h"

namespace apb {
namespace cheader {

// C 매크로 식별자로 안전하게: ASCII 영숫자가 아니면 '_'로 바꾸고 대문자화.
QString macroIdent(const QString& raw);

// C 주석에 넣어도 안전하게: "*/"와 제어문자·줄바꿈을 무해화한다.
QString commentSafe(const QString& raw);

// macroIdent 결과가 '_'로 시작하면 C99 예약 식별자이므로 "M"을 앞에 붙인다.
QString c99Prefix(const QString& raw);

// "#define NAME   value" 한 줄(이름 열 정렬).
QString defineLine(const QString& name, const QString& value);

QString hexWord(quint32 value);
QString hexOffset3(int addr);
QString registerSection(const RtlDesign& design, const QString& prefix);
QString signalSection(const RtlDesign& design, const QString& prefix);

// 레지스터(BYTE_xxx) 매크로 기본 이름을 이미 쓰인 이름으로 채워 돌려준다.
QSet<QString> usedMacroBases(const QString& prefix, const RtlDesign& design);

// 신호 매크로 기본 이름이 이미 쓰인 이름과 겹치면 접미사(_2, _3…)를 붙여
// 겹치지 않는 식별자를 돌려주고, 그 기본 이름들을 used에 등록한다.
QString uniqueSignalIdent(const QString& prefix, const QString& rawName,
                          const QList<int>& words, QSet<QString>& used);

}  // namespace cheader
}  // namespace apb
