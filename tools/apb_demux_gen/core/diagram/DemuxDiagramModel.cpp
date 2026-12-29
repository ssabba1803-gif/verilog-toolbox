#include "diagram/DemuxDiagram.h"

namespace apb_demux {
namespace {

DiagramSlave toSlave(const Row& row) {
  DiagramSlave s;
  s.algorithm = row.algorithm;
  s.pselPort = row.pselPort();
  s.defineBase = row.defineBase;
  s.defineEnd = row.defineEnd;
  s.rangeText = row.rangeText();
  s.base = row.base;
  s.end = row.end;
  return s;
}

int indexOfSubTop(const QVector<DiagramSubTop>& list, const QString& sub) {
  for (int i = 0; i < list.size(); ++i) {
    if (list.at(i).subTop == sub) { return i; }
  }
  return -1;
}

int selectedSlaveIndex(const QVector<DiagramSlave>& slaves,
                       const QVector<Row>& rows, int rowIndex) {
  if (rowIndex < 0 || rowIndex >= rows.size()) { return -1; }
  const Row& sel = rows.at(rowIndex);
  for (int i = 0; i < slaves.size(); ++i) {
    const DiagramSlave& s = slaves.at(i);
    const bool same = s.algorithm == sel.algorithm &&
                      s.base == sel.base && s.end == sel.end;
    if (same) { return i; }
  }
  return -1;
}

}  // namespace

DiagramModel buildDiagramModel(const DemuxResult& res, const QString& subTop,
                               int selectedRowIndex) {
  DiagramModel model;
  for (const QString& sub : res.subTops) {
    DiagramSubTop st;
    st.subTop = sub;
    st.moduleName = QStringLiteral("apb_demux_") + sub;
    for (int idx : res.groups.value(sub)) {
      st.slaves.append(toSlave(res.rows.at(idx)));
    }
    model.subTops.append(st);
  }
  if (subTop.isEmpty()) {
    model.overview = !model.subTops.isEmpty();
    return model;
  }
  int mi = indexOfSubTop(model.subTops, subTop);
  if (mi < 0) { mi = model.subTops.isEmpty() ? -1 : 0; }
  if (mi < 0) { return model; }
  model.subTop = model.subTops.at(mi).subTop;
  model.moduleName = model.subTops.at(mi).moduleName;
  model.slaves = model.subTops.at(mi).slaves;
  if (selectedRowIndex < 0 || selectedRowIndex >= res.rows.size()) {
    return model;
  }
  if (res.rows.at(selectedRowIndex).subTop != model.subTop) { return model; }
  model.selectedIndex =
      selectedSlaveIndex(model.slaves, res.rows, selectedRowIndex);
  return model;
}

QString buildDiagramSvg(const DiagramModel& model) {
  if (model.overview) { return dgdetail::overviewSvg(model); }
  return dgdetail::moduleSvg(model);
}

}  // namespace apb_demux
