#include "XlsxCellValue.h"

// OpenXLSX 없이 빌드할 때의 스텁. 기존 도구별 #else 스텁과 동작이 같다.
namespace toolbox {

std::string xlsxCellStdText(OpenXLSX::XLWorksheet&, uint32_t, uint16_t,
                            const XlsxCellOptions&) {
  return std::string();
}

std::vector<std::string> xlsxRowStdTexts(OpenXLSX::XLRow&, uint16_t,
                                         const XlsxCellOptions&) {
  return {};
}

std::string xlsxStdTextAt(const std::vector<std::string>&, uint16_t) {
  return std::string();
}

QStringList xlsxRowTexts(OpenXLSX::XLRow&, int, const XlsxCellOptions&) {
  return QStringList();
}

QString xlsxRowTextAt(const QStringList&, int) { return QString(); }

uint32_t xlsxSheetRowCount(OpenXLSX::XLWorksheet&) { return 0; }

int xlsxSheetLastRow(OpenXLSX::XLWorksheet&, int) { return 0; }

}  // namespace toolbox
