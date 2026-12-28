#pragma once
#include <string>
#include "ExcelBook.h"

#ifdef VPE_HAS_XLSXWRITER
#include <xlsxwriter.h>

namespace vpe {
lxw_error writePortsSheet(lxw_workbook* wb, const std::string& name,
                          const ModuleInfo& module);
// 연접 연결 행이 하나라도 있으면 "연접 분해" 시트를 쓴다.
bool hasConcatRows(const ExcelBook& book);
lxw_error writeConcatSheet(lxw_workbook* wb, const ExcelBook& book);
lxw_error writeDetailsSheet(lxw_workbook* wb, const ExcelBook& book);
lxw_error writeReportSheet(lxw_workbook* wb, const ExcelBook& book);
lxw_error writeChangesSheet(lxw_workbook* wb, const ExcelBook& book);
}  // namespace vpe
#endif
