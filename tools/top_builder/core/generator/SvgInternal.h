#pragma once
#include <QString>
#include <QVector>
#include "types/NetInfo.h"
#include "types/TopModel.h"

namespace top {
namespace svgdetail {

struct Pt {
  int x = 0;
  int y = 0;
};

struct PortGeom {
  int netIndex = 0;
  QString name;
  QString width;
  int y = 0;
};

struct ModuleGeom {
  int moduleIndex = 0;
  int x = 0;
  int y = 0;
  int w = 360;
  int h = 0;
  QVector<int> rowY;
};

struct DiagramLayout {
  int width = 1200;
  int height = 0;
  int boxX = 420;
  int boxW = 360;
  int bottomY = 0;
  int bottomRoutes = 0;
  QVector<PortGeom> inputs;
  QVector<PortGeom> outputs;
  QVector<ModuleGeom> modules;
};

const int kHeaderH = 28;
const int kRowH = 18;
const int kPortH = 26;
const int kPortPitch = 34;
const int kTopStart = 84;

QString xmlEscape(const QString& text);
QString svgRect(int x, int y, int w, int h, const QString& fill,
                const QString& stroke, int rx = 6);
QString svgText(int x, int y, const QString& text, const QString& fill,
                int size, bool bold, const QString& anchor);

DiagramLayout layoutDiagram(const QVector<ModuleSource>& modules,
                            const QVector<NetInfo>& nets);
const PortGeom* findPort(const QVector<PortGeom>& ports, int netIndex);
bool findPin(const DiagramLayout& lay, const QVector<ModuleSource>& modules,
             const NetUse& use, Pt& out);
QString polyPath(const QVector<Pt>& pts, const QString& color);
QString bottomRoute(const Pt& src, const Pt& dst, int bottomY, int seq);

void emitInputNet(const NetInfo& net, const DiagramLayout& lay,
                  const QVector<ModuleSource>& mods, int netIndex, int seq,
                  QString& out);
QString emitWires(const DiagramLayout& lay,
                  const QVector<ModuleSource>& modules,
                  const QVector<NetInfo>& nets);
QString emitModules(const DiagramLayout& lay,
                    const QVector<ModuleSource>& modules);
QString emitPorts(const DiagramLayout& lay);

}  // namespace svgdetail
}  // namespace top
