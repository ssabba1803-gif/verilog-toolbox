#pragma once
#include <QString>
#include <QVector>
#include "types/DemuxTypes.h"

namespace apb_demux {

struct DiagramSlave {
  QString algorithm;
  QString pselPort;
  QString defineBase;
  QString defineEnd;
  QString rangeText;
  quint16 base = 0, end = 0;
};

struct DiagramSubTop {
  QString subTop;
  QString moduleName;
  QVector<DiagramSlave> slaves;
};

struct DiagramModel {
  bool overview = false;
  bool topModule = false;
  QString subTop;
  QString moduleName;
  QVector<DiagramSlave> slaves;
  int selectedIndex = -1;
  QVector<DiagramSubTop> subTops;
};

// 필터 칩/연결도에서 apb_demux_top을 가리키는 특수 키.
QString topDiagramKey();

// subTop가 비면 전체 SubTop 개요, 아니면 해당 apb_demux_<SubTop> 연결도.
// selectedRowIndex는 Result::rows 인덱스(-1이면 강조 없음).
DiagramModel buildDiagramModel(const DemuxResult& res, const QString& subTop,
                               int selectedRowIndex);

// 흰 캔버스(800x600) SVG 문자열. PPT 복사에도 같은 문자열을 쓴다.
QString buildDiagramSvg(const DiagramModel& model);

}  // namespace apb_demux
