#include "diagram/DemuxDiagram.h"
#include "generator/TopGen.h"
#include "validator/SubTopRules.h"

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

void fillTopModel(DiagramModel& model, const DemuxResult& res,
                  int selectedRowIndex) {
  model.topModule = true;
  model.moduleName = topModuleName();
  for (const QString& sub : res.subTops) {
    const int n = subrules::uniqueRows(res, sub).size();
    DiagramSlave s;
    s.algorithm = sub;
    s.pselPort = QStringLiteral("PSEL_") + sub;
    s.rangeText = n == 0 ? QStringLiteral("고유 0개")
                         : QString("고유 %1개").arg(n);
    model.slaves.append(s);
  }
  if (selectedRowIndex < 0 || selectedRowIndex >= res.rows.size()) {
    return;
  }
  const Row& sel = res.rows.at(selectedRowIndex);
  if (sel.all || sel.targets.size() != 1) { return; }
  model.selectedIndex = res.subTops.indexOf(sel.targets.at(0));
}

}  // namespace

QString topDiagramKey() { return QStringLiteral("__top__"); }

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
  if (subTop == topDiagramKey()) {
    fillTopModel(model, res, selectedRowIndex);
    return model;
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
  if (!res.groups.value(model.subTop).contains(selectedRowIndex)) {
    return model;
  }
  model.selectedIndex =
      selectedSlaveIndex(model.slaves, res.rows, selectedRowIndex);
  return model;
}

QString buildDiagramSvg(const DiagramModel& model) {
  if (model.overview) { return dgdetail::overviewSvg(model); }
  return dgdetail::moduleSvg(model);
}

}  // namespace apb_demux
