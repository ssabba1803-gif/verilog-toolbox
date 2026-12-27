#pragma once
#include <QString>
#include <QVector>
#include "types/BypassTypes.h"

#ifdef BP_HAS_OPENXLSX
namespace OpenXLSX {
class XLDocument;
}

namespace bypass {
namespace xdetail {

// 열어 둔 문서에서 Ports 시트를 찾아 모든 행을 읽고 Design을 완성한다.
bool readInside(OpenXLSX::XLDocument& doc, const QString& path,
                const QString& fileName, Design& out,
                QVector<SourceError>& errors);

}  // namespace xdetail
}  // namespace bypass
#endif
