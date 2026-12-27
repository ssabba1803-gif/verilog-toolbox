#pragma once
#include <QString>
#include <QStringList>
#include <QVector>
#include "types/MemTypes.h"

#ifdef MEM_HAS_OPENXLSX
namespace OpenXLSX {
class XLDocument;
class XLRow;
class XLWorksheet;
}

namespace mem {
namespace xdetail {

// 행 하나의 셀 값을 왼쪽부터 maxCol개까지 읽는다(큰 시트 O(행²) 회피).
QStringList rowTexts(OpenXLSX::XLRow& row, int maxCol);
QString cellAt(const QStringList& cells, int column);
bool allEmpty(const QStringList& cells);
bool rowCapOk(OpenXLSX::XLWorksheet& ws, const QString& file,
              QVector<SourceError>& errors);

bool readConfigSheet(OpenXLSX::XLDocument& doc, const QString& sheet,
                     const QString& file, Design& out,
                     QVector<SourceError>& errors);
bool readPortsSheet(OpenXLSX::XLDocument& doc, const QString& sheet,
                    const QString& file, Design& out,
                    QVector<SourceError>& errors);

}  // namespace xdetail
}  // namespace mem
#endif
