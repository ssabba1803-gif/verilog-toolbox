#include "io/EditedWorkbookInternal.h"
#ifdef TOP_HAS_OPENXLSX
#include <OpenXLSX.hpp>
#include <exception>
#include "XlsxCellLimit.h"
#include "parser/SheetPick.h"
#include "parser/XlsxCell.h"

namespace top {
namespace editdetail {
namespace {

bool pickSheet(OpenXLSX::XLDocument& doc, QString& sheetName) {
  auto wb = doc.workbook();
  QStringList names;
  for (const std::string& n : wb.worksheetNames()) {
    names.append(QString::fromStdString(n));
  }
  sheetName = pickPortsSheet(names);
  return !sheetName.isEmpty();
}

bool headerOk(OpenXLSX::XLWorksheet& ws) {
  return cellText(ws, 1, 4).trimmed() == QLatin1String("Top Net Name") &&
         cellText(ws, 1, 5).trimmed() == QLatin1String("Top Type");
}

void setCell(OpenXLSX::XLWorksheet& ws, int row, uint16_t col,
             const QString& text) {
  auto cell = ws.cell(OpenXLSX::XLCellReference(
      static_cast<uint32_t>(row), col));
  if (text.isEmpty()) {
    cell.value().clear();
    return;
  }
  cell.value() = text.toUtf8().toStdString();
}

}  // namespace

bool writeCells(const QString& workPath, const QMap<int, RowEdit>& edits,
                QString& error) {
  try {
    OpenXLSX::XLDocument doc;
    doc.open(workPath.toUtf8().toStdString());
    QString sheetName;
    if (!pickSheet(doc, sheetName)) {
      doc.close();
      error = "Ports 시트를 찾을 수 없습니다. Port Extractor가 만든 .xlsx인지"
              " 확인하세요.";
      return false;
    }
    auto wb = doc.workbook();
    auto ws = wb.worksheet(sheetName.toUtf8().toStdString());
    if (!headerOk(ws)) {
      doc.close();
      error = "Top Net Name / Top Type 열이 없습니다(3열 양식).";
      return false;
    }
    for (auto it = edits.constBegin(); it != edits.constEnd(); ++it) {
      if (it.key() < 2 || it.key() > kPortsReadRowCap) {
        doc.close();
        error = QString("수정할 행 번호 %1이(가) 올바르지 않습니다.")
                    .arg(it.key());
        return false;
      }
      const QString net = it.value().topNet.trimmed();
      const QString type = it.value().topType.trimmed();
      // 공통 Excel 셀 한도(32,767자) 검사.
      if (!toolbox::xlsxCellTextFits(net) ||
          !toolbox::xlsxCellTextFits(type)) {
        doc.close();
        error = toolbox::xlsxCellLimitMessage(
            QString("행 %1").arg(it.key()), qMax(net.size(), type.size()));
        return false;
      }
      setCell(ws, it.key(), 4, net);
      setCell(ws, it.key(), 5, type);
    }
    doc.save();
    doc.close();
    return true;
  } catch (const std::exception&) {
    error = "Excel 파일에 수정 값을 쓰지 못했습니다. 파일이 깨졌거나 다른 "
            "프로그램에서 열려 있는지 확인하세요.";
    return false;
  } catch (...) {
    error = "Excel 파일에 수정 값을 쓰지 못했습니다(알 수 없는 오류).";
    return false;
  }
}

}  // namespace editdetail
}  // namespace top
#endif
