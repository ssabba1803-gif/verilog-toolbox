#include "exporter/ExcelWriter.h"

#ifdef VPE_HAS_OPENXLSX
#include <cstdint>
#include <exception>
#include <sstream>
#include <OpenXLSX.hpp>

namespace vpe {
namespace {
std::string probeCellText(OpenXLSX::XLWorksheet& ws, uint32_t r,
                          uint16_t c) {
  OpenXLSX::XLCellValue value =
      ws.cell(OpenXLSX::XLCellReference(r, c)).value();
  if (value.type() == OpenXLSX::XLValueType::Empty) { return ""; }
  if (value.type() == OpenXLSX::XLValueType::String) {
    return value.get<std::string>();
  }
  if (value.type() == OpenXLSX::XLValueType::Integer) {
    return std::to_string(value.get<int64_t>());
  }
  if (value.type() == OpenXLSX::XLValueType::Float) {
    std::ostringstream os;
    os.precision(15);
    os << value.get<double>();
    return os.str();
  }
  return "";
}
}  // namespace

bool readPortsSheetRow(const std::string& path, const std::string& sheetName,
                       unsigned int rowNumber, std::vector<std::string>& out,
                       std::string& error) {
  out.clear();
  try {
    OpenXLSX::XLDocument doc;
    doc.open(path);
    auto wb = doc.workbook();
    auto ws = wb.worksheet(sheetName);
    for (uint16_t c = 1; c <= 6; ++c) {
      out.push_back(probeCellText(ws, rowNumber, c));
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
bool readPortsSheetRow(const std::string&, const std::string&,
                       unsigned int, std::vector<std::string>& out,
                       std::string& error) {
  out.clear();
  error = "Excel을 읽는 기능이 포함되지 않은 빌드입니다.";
  return false;
}
}  // namespace vpe
#endif
