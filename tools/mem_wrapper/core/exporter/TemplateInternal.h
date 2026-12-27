#pragma once
#include <QString>

#ifdef MEM_HAS_XLSXWRITER
#include <xlsxwriter.h>

namespace mem {
namespace tpldetail {

bool writeBook(const QString& tempPath, QString& error);
lxw_error writeConfigSheet(lxw_workbook* wb, lxw_worksheet* ws,
                           lxw_format* bold);
lxw_error writePortsSheet(lxw_workbook* wb, lxw_worksheet* ws,
                          lxw_format* bold);
lxw_error writeExamplesSheet(lxw_workbook* wb, lxw_worksheet* ws,
                             lxw_format* bold);
lxw_error writeCell(lxw_worksheet* ws, uint32_t r, uint16_t c,
                    const QString& text, lxw_format* fmt);
void setColWidths(lxw_worksheet* ws, const double* widths, int count);

}  // namespace tpldetail
}  // namespace mem
#endif
