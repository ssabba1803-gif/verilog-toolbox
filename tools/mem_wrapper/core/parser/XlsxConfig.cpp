#include "parser/XlsxInternal.h"
#ifdef MEM_HAS_OPENXLSX
#include <OpenXLSX.hpp>
#include "parser/TextCheck.h"

namespace mem {
namespace xdetail {

bool readConfigSheet(OpenXLSX::XLDocument& doc, const QString& sheet,
                     const QString& file, Design& out,
                     QVector<SourceError>& errors) {
  auto ws = doc.workbook().worksheet(sheet.toStdString());
  if (!rowCapOk(ws, file, errors)) { return false; }
  bool ok = true;
  for (auto& row : ws.rows()) {
    const int r = static_cast<int>(row.rowNumber());
    if (r < 2) { continue; }
    const QStringList cells = rowTexts(row, 3);
    const QString key = normalizeKey(cellAt(cells, 1));
    const QString val = cellAt(cells, 2).trimmed();
    if (key.isEmpty() && val.isEmpty()) { continue; }
    if (key.isEmpty()) {
      errors << excelErr(file, r, "A",
          "설정 이름(Setting)이 비어 있습니다.",
          "Setting 열에 설정 이름을 적거나 그 행을 지우세요.");
      ok = false;
      continue;
    }
    if (out.settings.contains(key)) {
      errors << excelErr(file, r, "A",
          QString("설정 '%1'이(가) 두 번 있습니다.").arg(key),
          "설정은 시트에 한 번씩만 적으세요.");
      ok = false;
      continue;
    }
    out.settings.insert(key, val);
    out.settingRows.insert(key, r);
  }
  return ok;
}

}  // namespace xdetail
}  // namespace mem
#endif
