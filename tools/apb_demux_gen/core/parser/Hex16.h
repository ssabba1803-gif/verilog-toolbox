#pragma once
#include <QString>
#include <QtGlobal>

namespace apb_demux {

// 16비트 hex 문자열(0x0000~0xFFFF)을 해석한다.
// 허용: 선택적 공백 + 0x/0X + 16진 숫자 1~4자리. 실패 시 cause에 한국어 사유.
bool parseHex16(const QString& text, quint16& value, QString& cause);

}  // namespace apb_demux
