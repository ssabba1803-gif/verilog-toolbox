#pragma once
#include <QString>
#include <QStringList>
#include "types/RtlDesign.h"

namespace apb {
namespace cheader {

// C 매크로 식별자로 안전하게: ASCII 영숫자가 아니면 '_'로 바꾸고 대문자화.
QString macroIdent(const QString& raw);

// "#define NAME   value" 한 줄(이름 열 정렬).
QString defineLine(const QString& name, const QString& value);

QString hexWord(quint32 value);
QString hexOffset3(int addr);
QString registerSection(const RtlDesign& design, const QString& prefix);
QString signalSection(const RtlDesign& design, const QString& prefix);

}  // namespace cheader
}  // namespace apb
