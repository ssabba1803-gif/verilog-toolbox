#pragma once
#include <QString>
#include "types/TbTypes.h"

#ifdef TG_HAS_OPENXLSX
namespace OpenXLSX {
class XLWorksheet;
}

namespace tb {

QString moduleFromStem(const QString& path);
bool readPorts(OpenXLSX::XLWorksheet& ws, const QString& fileName,
               TbDesign& out, QString& error);

}  // namespace tb
#endif
