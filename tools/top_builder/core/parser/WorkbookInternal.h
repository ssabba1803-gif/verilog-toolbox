#pragma once
#include <QString>
#include <QVector>
#include "types/TopError.h"
#include "types/TopModel.h"
#ifdef TOP_HAS_OPENXLSX
#include <OpenXLSX.hpp>

namespace top {
namespace wbdetail {

// 파일 단위(행·열 없음) 오류를 errors에 추가한다.
void addFileError(QVector<SourceError>& errors, const QString& fileName,
                  const QString& cause, const QString& action);

// 시트 헤더(D1=Top Net Name, E1=Top Type)를 검사한다.
bool checkHeader(OpenXLSX::XLWorksheet& ws, const QString& fileName,
                 QVector<SourceError>& errors);

// Excel 한 행을 읽어 검증하고 out.rows에 추가한다(빈 행은 건너뜀).
void readOneWorkbookRow(OpenXLSX::XLRow& row, int r,
                        const QString& fileName, bool hasCheck,
                        ModuleSource& out, QVector<SourceError>& errors);
// "연접 분해" 시트가 있으면 읽어 out.concatRows에 담는다.
void readConcatSheet(OpenXLSX::XLDocument& doc, const QString& fileName,
                     ModuleSource& out, QVector<SourceError>& errors);

// 문서 하나에서 Ports 시트를 찾아 모든 행을 읽어 검증한다.
bool readOpenDoc(OpenXLSX::XLDocument& doc, const FoundFile& file,
                 ModuleSource& out, QVector<SourceError>& errors);

}  // namespace wbdetail
}  // namespace top
#endif
