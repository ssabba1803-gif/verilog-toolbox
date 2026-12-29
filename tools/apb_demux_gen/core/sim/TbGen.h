#pragma once
#include <QString>
#include <QVector>
#include "types/DemuxTypes.h"

namespace apb_demux {

// 이 모듈(SubTop)에서 매핑되지 않은 대표 주소들(BASE-1, END+1, 빈 갭, 0xFFFF).
QVector<quint16> collectUnmappedAddresses(const QVector<Row>& groupRows);

// 동적 검증용 자동 테스트벤치(tb_apb_demux_<SubTop>.v) 텍스트.
// 스펙: 하나핫 PSEL, M_PSEL=0, PREADY/PRDATA/PSLVERR 전달(0/1 모두),
//       미매핑 주소 기본 응답(1 / 0 / 0).
QString buildTestbench(const ModuleUnit& unit, const QVector<Row>& groupRows);

QString testbenchFileName(const QString& subTop);

}  // namespace apb_demux
