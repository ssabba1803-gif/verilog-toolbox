#pragma once
#include <QString>

namespace toolbox {

// Excel 셀 하나의 문자열 한도(문자 수). 넘으면 저장 오류로 처리한다.
inline constexpr int kExcelCellMaxChars = 32767;

// 셀에 넣을 문자열이 Excel 한도 이하인지 검사한다.
bool xlsxCellTextFits(const QString& text);

// 한도 초과 시 보여 줄 공통 오류 문구.
QString xlsxCellLimitMessage(const QString& where, int chars);

}  // namespace toolbox
