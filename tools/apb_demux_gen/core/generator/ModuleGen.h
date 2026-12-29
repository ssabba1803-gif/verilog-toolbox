#pragma once
#include <QString>
#include <QVector>
#include "types/DemuxTypes.h"

namespace apb_demux {

// SubTop 하나의 apb_demux_<SubTop>.v 텍스트를 만든다.
// rows는 이 SubTop에 속한 행들(주소 순서 그대로 사용).
QString buildModuleVerilog(const QString& subTop, const QVector<Row>& rows);

QString moduleFileName(const QString& subTop);

}  // namespace apb_demux
