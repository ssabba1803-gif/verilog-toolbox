#pragma once
#include <QString>
#include <QVector>
#include "types/TopError.h"
#include "types/TopModel.h"
#ifdef TOP_HAS_OPENXLSX
#include <OpenXLSX.hpp>

namespace top {
namespace wbdetail {

// Ports 시트 머리글에서 찾은 열 위치(1-based).
// 매크로 열(USE_FPGA · USE_DDR 등)은 열 머리글을 그대로 매크로 이름으로 쓴다.
struct MacroColumn {
  QString macro;    // 정규화된 매크로 이름(예: USE_FPGA)
  int col = 0;      // 1-based 열 번호
  int mode = 0;     // 0=일반 매크로 열, 1=구 FPGA_RSTN, 2=구 COND/FPGA_COND
};

struct WorkbookColumns {
  int checkCol = 0;              // "점검" 열(없으면 0)
  QVector<MacroColumn> macros;   // 조건 매크로 열 목록
};

// 파일 단위(행·열 없음) 오류를 errors에 추가한다.
void addFileError(QVector<SourceError>& errors, const QString& fileName,
                  const QString& cause, const QString& action);

// 시트 헤더(D1=Top Net Name, E1=Top Type)를 검사하고 조건 열을 찾는다.
bool checkHeader(OpenXLSX::XLWorksheet& ws, const QString& fileName,
                 QVector<SourceError>& errors, WorkbookColumns& cols);

// Excel 한 행을 읽어 검증하고 out.rows에 추가한다(빈 행은 건너뜀).
void readOneWorkbookRow(OpenXLSX::XLRow& row, int r,
                        const QString& fileName, const WorkbookColumns& cols,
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
