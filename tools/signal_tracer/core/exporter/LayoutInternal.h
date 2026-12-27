#pragma once
#include <string>
#include <vector>
#include "../tracer/TraceTypes.h"
#include "LayoutBuilder.h"
#include "LayoutPlan.h"

namespace sig {

// 720 x 540 pt 4:3 캔버스 공통 좌표 (모든 Layout*.cpp가 공유).
namespace lay {
inline constexpr double kW = 720;
inline constexpr double kH = 540;
inline constexpr double kPanelX = 30;
inline constexpr double kPanelY = 96;
inline constexpr double kPanelW = 660;
inline constexpr double kPanelH = 248;
inline constexpr double kContentTop = 124;
inline constexpr double kContentBottom = 336;
inline constexpr double kLeftX = 46;
inline constexpr double kLeftW = 150;
inline constexpr double kRightX = 474;
inline constexpr double kRightW = 196;
inline constexpr double kJunctionX = 306;
inline constexpr double kTrunkX = 202;
}  // namespace lay

struct RowItem {
  std::string kind, instance, portSlice, fileLine, note, color;
};

struct Box {
  double x = 0, y = 0, w = 0, h = 0;
};

struct StackGeom {
  double startY = 0;
  double boxH = 0;
  double gap = 0;
  int slots = 0;
};

StackGeom stackGeom(int slots, double gap, double maxH);

std::string signalTitle(const TraceResult& r);
std::string subtitleText(const TraceResult& r);
std::string roleTag(const TraceNode& n);
std::string nodeColor(const TraceNode& n);
std::string nodeFill(const TraceNode& n);
std::string leafName(const std::string& path);
std::string portTight(const TraceNode& n);    // "o_irq_vec[3:0]"
std::string portSpaced(const TraceNode& n);   // "o_irq_vec [3:0]"
std::string fileLineText(const TraceNode& n); // "file.v:118"
std::string joinWarnings(const std::vector<std::string>& w);
std::vector<RowItem> buildRows(const TraceResult& r);

void drawSourceBox(LayoutPlan& plan, const Box& b, const TraceNode& n,
                   const std::string& tag);
void drawTargetBox(LayoutPlan& plan, const Box& b, const TraceNode& n,
                   const std::string& tag);
void drawGhostBox(LayoutPlan& plan, const Box& b,
                  const std::string& title, const std::string& sub,
                  bool amber);
void drawMoreSlot(LayoutPlan& plan, const Box& b, int moreCount);
std::string branchColor(const TraceNode& n, const std::string& trunk);
std::string branchLabel(const TraceNode& n, const TraceResult& r);
void drawConnectors(LayoutPlan& plan, const TraceResult& r,
                    const std::vector<Box>& rbox,
                    const std::vector<const TraceNode*>& right,
                    const Box& firstLeft, double topY, double botY,
                    const std::string& trunk);
void drawDiagramExtras(LayoutPlan& plan, const TraceResult& r,
                       const StackGeom& gl, const StackGeom& gr,
                       int lShown, int rShown, bool hasL, bool hasR);

void buildHeader(LayoutPlan& plan, const SlideSpec& spec);
void buildDiagram(LayoutPlan& plan, const SlideSpec& spec);
void buildTable(LayoutPlan& plan, const SlideSpec& spec);
void buildFooter(LayoutPlan& plan, const SlideSpec& spec);

}  // namespace sig
