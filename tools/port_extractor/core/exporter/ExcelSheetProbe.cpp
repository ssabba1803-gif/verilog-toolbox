#include "exporter/ExcelWriter.h"

#ifdef VPE_HAS_OPENXLSX
#include <cstdint>
#include <exception>
#include <string>
#include <OpenXLSX.hpp>
#include "XlsxCellValue.h"

namespace vpe {
namespace {
// 기존 probe 표기: 부동소수 15자리, Boolean/Error는 빈 문자열.
constexpr toolbox::XlsxCellOptions kOpt{15, false, false};
std::string probeCellText(OpenXLSX::XLWorksheet& ws, uint32_t r,
                          uint16_t c) {
  return toolbox::xlsxCellStdText(ws, r, c, kOpt);
}
}  // namespace

bool readSheetRowN(const std::string& path, const std::string& sheetName,
                   unsigned int rowNumber, unsigned int cellCount,
                   std::vector<std::string>& out, std::string& error) {
  out.clear();
  try {
    OpenXLSX::XLDocument doc;
    doc.open(path);
    auto wb = doc.workbook();
    auto ws = wb.worksheet(sheetName);
    for (unsigned int c = 1; c <= cellCount; ++c) {
      out.push_back(probeCellText(ws, rowNumber,
                                  static_cast<uint16_t>(c)));
    }
    doc.close();
    return true;
  } catch (const std::exception&) {
    error = "Excel 파일을 읽지 못했습니다. 깨졌거나 Excel 형식이 아닙니다.";
    return false;
  }
}

bool readPortsSheetRow(const std::string& path, const std::string& sheetName,
                       unsigned int rowNumber, std::vector<std::string>& out,
                       std::string& error) {
  return readSheetRowN(path, sheetName, rowNumber, 6, out, error);
}

bool excelSheetExists(const std::string& path, const std::string& sheetName,
                      bool& exists, std::string& error) {
  exists = false;
  try {
    OpenXLSX::XLDocument doc;
    doc.open(path);
    auto wb = doc.workbook();
    for (const std::string& n : wb.worksheetNames()) {
      if (n == sheetName) { exists = true; }
    }
    doc.close();
    return true;
  } catch (const std::exception&) {
    error = "Excel 파일을 읽지 못했습니다. 깨졌거나 Excel 형식이 아닙니다.";
    return false;
  }
}
}  // namespace vpe
#else
namespace vpe {
bool readSheetRowN(const std::string&, const std::string&, unsigned int,
                   unsigned int, std::vector<std::string>& out,
                   std::string& error) {
  out.clear();
  error = "Excel을 읽는 기능이 포함되지 않은 빌드입니다.";
  return false;
}

bool readPortsSheetRow(const std::string& path, const std::string& sheet,
                       unsigned int row, std::vector<std::string>& out,
                       std::string& error) {
  return readSheetRowN(path, sheet, row, 6, out, error);
}

bool excelSheetExists(const std::string&, const std::string&, bool& exists,
                      std::string& error) {
  exists = false;
  error = "Excel을 읽는 기능이 포함되지 않은 빌드입니다.";
  return false;
}
}  // namespace vpe
#endif
