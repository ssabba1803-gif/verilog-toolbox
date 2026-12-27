#pragma once
#include <QString>
#include "../types/ReportTypes.h"

#ifdef HIER_HAS_XLSXWRITER
struct lxw_workbook;
#endif

namespace hv {

// ReportBook(4시트)을 실제 4시트 .xlsx로 저장한다(libxlsxwriter).
bool writeReportXlsx(const QString& path, const ReportBook& book,
                     QString& error);

#ifdef HIER_HAS_XLSXWRITER
// 시트 하나(헤더 굵게 + 데이터 행 + 열 너비 + 고정 머리글)를 쓴다.
int writeXlsxSheet(::lxw_workbook* wb, const SheetModel& sheet);
#endif

}  // namespace hv
