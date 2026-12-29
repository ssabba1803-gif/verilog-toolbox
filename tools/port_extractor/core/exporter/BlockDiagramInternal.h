#pragma once
#include <string>
#include <vector>
#include "BlockDiagram.h"

namespace vpe {
namespace bd {

constexpr double kW = 720.0;
constexpr double kH = 540.0;
constexpr double kBoxX = 240.0;
constexpr double kBoxY = 24.0;
constexpr double kBoxW = 240.0;
constexpr double kBoxH = 416.0;
constexpr double kTitleH = 66.0;
constexpr double kPillW = 120.0;
constexpr double kPillH = 22.0;
constexpr double kLeftX = 36.0;
constexpr double kRightX = 564.0;
constexpr double kLeftStart = 156.0;
constexpr double kRightEnd = 564.0;

struct SideRow {
  const PortInfo* p = nullptr;
  double cy = 0.0;
  double rowH = 0.0;
  double font = 10.0;
  bool showPill = false;
  bool showNet = false;
};

struct SideLayout {
  std::vector<SideRow> rows;
  double rowH = 0.0;
  double font = 10.0;
};

std::string esc(const std::string& s);
std::string fmt(double v);
std::string portLabel(const PortInfo& p);
std::string pillText(const PortInfo& p);
int sideOf(const PortInfo& p);  // 0 input, 1 output, 2 inout
const char* arrowColor(int side);
const char* pillFill(int side);
const char* pillStroke(int side);
const char* pillInk(int side);
SideLayout layoutSide(const std::vector<const PortInfo*>& ports,
                      double top, double height);
std::vector<const PortInfo*> portsOfSide(const ModuleInfo& m, int side);
const PortInfo* activeOf(const ModuleInfo& m, const BlockDiagramOptions& opt);
bool isBus(const PortInfo& p);
bool hasIssue(const PortInfo& p);
std::string busLabel(const PortInfo& p);
std::string cutText(const std::string& s, size_t n);
void haloH(std::string& o, double x1, double x2, double cy, double w);
void haloV(std::string& o, double x, double y1, double y2, double w);
void slashH(std::string& o, double x, double cy, const char* c);
void slashV(std::string& o, double x, double y, const char* c);
void warnBadge(std::string& o, double x, double cy);
void appendBackdrop(std::string& o);
void appendBox(std::string& o, const ModuleInfo& m, const std::string& inst);
void appendSides(std::string& o, const ModuleInfo& m,
                 const BlockDiagramOptions& opt);
void appendSide(std::string& o, const ModuleInfo& m, int side,
                const BlockDiagramOptions& opt);
void appendInouts(std::string& o, const ModuleInfo& m,
                  const BlockDiagramOptions& opt);
void pill(std::string& o, double x, double cy, double h, const std::string& t,
          int side, double fs, bool active = false);
void arrowH(std::string& o, double x1, double x2, double cy, const char* c,
            double sw = 1.8);
void arrowV(std::string& o, double x, double y1, double y2, const char* c,
            double sw = 1.8);
void text(std::string& o, double x, double y, const char* anchor, double fs,
          const char* color, bool bold, const std::string& s, double op = 1.0);

}  // namespace bd
}  // namespace vpe
