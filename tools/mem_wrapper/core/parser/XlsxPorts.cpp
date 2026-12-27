#include "parser/XlsxInternal.h"
#ifdef MEM_HAS_OPENXLSX
#include <OpenXLSX.hpp>

namespace mem {
namespace xdetail {

bool readPortsSheet(OpenXLSX::XLDocument& doc, const QString& sheet,
                    const QString& file, Design& out,
                    QVector<SourceError>& errors) {
  auto ws = doc.workbook().worksheet(sheet.toStdString());
  if (!rowCapOk(ws, file, errors)) { return false; }
  for (auto& row : ws.rows()) {
    const int r = static_cast<int>(row.rowNumber());
    if (r < 2) { continue; }
    const QStringList cells = rowTexts(row, 4);
    if (allEmpty(cells)) { continue; }
    RawPort p;
    p.direction = cellAt(cells, 1).trimmed();
    p.bitDepth = cellAt(cells, 2).trimmed();
    p.signal = cellAt(cells, 3).trimmed();
    p.role = cellAt(cells, 4).trimmed();
    p.row = r;
    out.rawPorts << p;
  }
  if (out.rawPorts.isEmpty()) {
    errors << excelErr(file, 0, QString(),
        "Ports 시트에 포트가 한 개도 없습니다.",
        "Direction·Bit Depth·Signal Name·Role/IP Port를 채우세요.");
    return false;
  }
  return true;
}

}  // namespace xdetail
}  // namespace mem
#endif
