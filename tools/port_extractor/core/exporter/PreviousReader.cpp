#include "PreviousReader.h"

#ifdef VPE_HAS_OPENXLSX
#include <cstdint>
#include <exception>
#include "PreviousInternal.h"

namespace vpe {
bool readPreviousWorkbook(const std::string& path,
                          std::vector<PreviousPort>& out,
                          std::string& error) {
  out.clear();
  try {
    OpenXLSX::XLDocument doc;
    doc.open(path);
    std::vector<xlsdetail::DetailRow> details;
    std::string detailError;
    xlsdetail::readDetails(doc, details, detailError);
    if (!detailError.empty()) {
      error = detailError;
      doc.close();
      return false;
    }
    xlsdetail::DetailIndex detailIndex = xlsdetail::indexDetails(details);
    auto wb = doc.workbook();
    for (const std::string& sheet : wb.worksheetNames()) {
      bool isPorts = sheet == "Ports" || sheet.rfind("Ports_", 0) == 0;
      if (!isPorts) { continue; }
      auto ws = wb.worksheet(sheet);
      uint32_t last = ws.rowCount();
      if (last > kPreviousReadRowCap) {
        error = xlsdetail::rowCapError(sheet, last);
        doc.close();
        return false;
      }
      // 4열은 새 포맷에서 Top Net Name이다. 헤더가 Description일 때만 설명으로 읽는다.
      const bool descColumn =
          xlsdetail::cellText(ws, 1, 4) == "Description";
      for (auto& row : ws.rows()) {
        if (row.rowNumber() < 2) { continue; }
        const auto texts = xlsdetail::sheetRowTexts(row, 4);
        PreviousPort p;
        p.sheetName = sheet;
        p.direction = xlsdetail::cellTextAt(texts, 1);
        p.bitDepth = xlsdetail::cellTextAt(texts, 2);
        p.name = xlsdetail::cellTextAt(texts, 3);
        if (descColumn) { p.description = xlsdetail::cellTextAt(texts, 4); }
        if (p.name.empty()) { continue; }
        p.moduleName = xlsdetail::moduleFor(details, detailIndex, sheet,
                                            p.name);
        p.comment = xlsdetail::commentFor(details, detailIndex, p.moduleName,
                                          p.name);
        // 3열 Ports 시트에는 Description이 없어 Details 주석으로 보완한다.
        if (p.description.empty()) { p.description = p.comment; }
        out.push_back(p);
      }
    }
    doc.close();
    return true;
  } catch (const std::exception&) {
    error = "이전 Excel 파일을 읽지 못했습니다. Excel에서 다시 저장해 주세요.";
    return false;
  }
}
}  // namespace vpe
#else
namespace vpe {
bool readPreviousWorkbook(const std::string& path,
                          std::vector<PreviousPort>& out,
                          std::string& error) {
  (void)path;
  out.clear();
  error = "OpenXLSX가 연결되지 않았습니다";
  return false;
}
}  // namespace vpe
#endif
