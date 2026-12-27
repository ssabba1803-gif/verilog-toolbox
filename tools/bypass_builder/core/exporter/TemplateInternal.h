#pragma once
#include <QString>
#include "types/BypassTypes.h"

#ifdef BP_HAS_XLSXWRITER
namespace bypass {
namespace tpldetail {

// 6열 Ports 시트를 tempPath에 직접 쓴다(libxlsxwriter).
bool writeBook(const QString& tempPath, const Design* design,
               QString& error);

}  // namespace tpldetail
}  // namespace bypass
#endif
