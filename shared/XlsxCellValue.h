#pragma once
#include <QString>
#include <QStringList>
#include <cstdint>
#include <string>
#include <vector>

namespace OpenXLSX {
class XLRow;
class XLWorksheet;
}

// 도구마다 복제하던 OpenXLSX 셀 값 -> 문자열 변환을 한 곳에 모은다.
// 기존 도구별 표기(부동소수 정밀도, Error/Boolean 처리)는 옵션으로 유지한다.
namespace toolbox {

struct XlsxCellOptions {
  int floatPrecision = 15;  // 0 이하면 ostringstream 기본 정밀도(6)
  bool errorText = true;    // Error 셀을 "#ERROR"로 (false면 "")
  bool boolText = true;     // Boolean 셀을 "TRUE"/"FALSE"로 (false면 "")
};

// 셀 하나의 값을 UTF-8 문자열로 읽는다(1-based 행·열).
std::string xlsxCellStdText(OpenXLSX::XLWorksheet& sheet, uint32_t row,
                            uint16_t col, const XlsxCellOptions& opt);

// 행의 셀 값을 왼쪽부터 순서대로 읽어 열 번호(1-based) 위치에 담는다.
std::vector<std::string> xlsxRowStdTexts(OpenXLSX::XLRow& row, uint16_t maxCol,
                                         const XlsxCellOptions& opt);
std::string xlsxStdTextAt(const std::vector<std::string>& texts,
                          uint16_t col);

// Qt QStringList 버전(APB·Top·Mem·TB 기존 동작).
QStringList xlsxRowTexts(OpenXLSX::XLRow& row, int maxCol,
                         const XlsxCellOptions& opt);
QString xlsxRowTextAt(const QStringList& cells, int column);

uint32_t xlsxSheetRowCount(OpenXLSX::XLWorksheet& sheet);
int xlsxSheetLastRow(OpenXLSX::XLWorksheet& sheet, int cap);

}  // namespace toolbox
