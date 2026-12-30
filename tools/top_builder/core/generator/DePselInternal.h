#pragma once
#include <QPointF>
#include <QRectF>
#include <QString>
#include <QStringList>
#include <QVector>
#include "generator/DePselDiagram.h"

namespace top {
namespace dsvg {

// 캔버스·블록 기본 치수 (v2: 좌→우 파이프라인 + 상단 PSEL 버스).
constexpr double kBoxW = 150.0;
constexpr double kBoxH = 54.0;
constexpr double kZoneH = 48.0;
constexpr double kColGap = 104.0;
constexpr double kRowGap = 26.0;
constexpr double kLeft = 64.0;
constexpr double kTitleH = 76.0;
constexpr double kTopY = 92.0;
constexpr double kBusY = 168.0;
constexpr double kPipeTop = 236.0;
constexpr double kLaneStep = 8.0;
constexpr double kLabelH = 19.0;
constexpr double kLabelFs = 11.5;
constexpr double kMinW = 960.0;
constexpr double kMinH = 480.0;

// zone: 0 = PSEL 공급(버스 위), 1 = DE 파이프라인,
// 2 = APB/PSEL 전용(하단 별도 행)
struct NodeBox {
  QString id;
  QString title;
  QString sub;
  bool top = false;
  bool apbOnly = false;
  int zone = 1;
  int layer = 0;
  int row = 0;
  double x = 0.0;
  double y = 0.0;
  double w = kBoxW;
  double h = kBoxH;
};

struct EdgeLine {
  int from = 0;
  int to = 0;
  QString label;
  bool apb = false;
  bool multi = false;
  int fanout = 1;
  int arrow = 0;  // 0 = 오른쪽, 1 = 아래, -1 = 위
  int dropFrom = 2;  // PSEL 납하선이 시작되는 pts 인덱스
  QVector<QPointF> pts;  // 드라이버 → 로드 직교 폴리라인
  double lx = 0.0;
  double ly = 0.0;
  double lw = 0.0;
  double lh = kLabelH;
};

struct Drawn {
  QVector<NodeBox> nodes;
  QVector<EdgeLine> edges;
  QStringList unconnNotes;
  double width = kMinW;
  double height = kMinH;
  double busY = 0.0;
  double busX0 = 0.0;
  double busX1 = 0.0;
  double trunkX = 0.0;
  double rowLineY = 0.0;
  double railEndX = 0.0;
  double splitY = 0.0;
  double footerY = 0.0;
  double pipeTop = 0.0;
  double pipeBottom = 0.0;
  bool hasBus = false;
  bool hasBottomRail = false;
};

template <typename T>
QVector<T> depFill(int n, const T& v) {
  QVector<T> out;
  for (int i = 0; i < n; ++i) { out.append(v); }
  return out;
}

template <typename T>
QVector<T> depNew(int n) {
  QVector<T> out;
  for (int i = 0; i < n; ++i) { out.append(T()); }
  return out;
}

Drawn layoutDrawn(const DePselDiagram& dg, const QString& topName);
void classifyZones(Drawn& d);
void assignLayers(Drawn& d);
void placeColumns(Drawn& d);
void placeBusZones(Drawn& d);
void routeEdges(Drawn& d);
void placeLabels(Drawn& d);

QString num(double v);
double textPx(const QString& text, double fontSize);
QString edgeLabelText(const EdgeLine& e);
void addText(QString& o, double x, double y, const QString& anchor,
             double fs, const QString& fill, bool bold, const QString& s,
             bool dim = false);

void emitBusSvg(QString& o, const Drawn& d, const QString& hl);
void emitEdgeSvg(QString& o, const Drawn& d, const EdgeLine& e, bool dim);
void emitLabelSvg(QString& o, const Drawn& d, const EdgeLine& e, bool dim);

}  // namespace dsvg
}  // namespace top
