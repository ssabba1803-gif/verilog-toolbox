#pragma once
#include <QString>
#include "diagram/DemuxDiagram.h"

namespace apb_demux {
namespace dgdetail {

inline constexpr const char* kBlue = "#2563EB";
inline constexpr const char* kOrange = "#EA580C";
inline constexpr const char* kSlate = "#94A3B8";
inline constexpr const char* kPurple = "#7C3AED";
inline constexpr const char* kInk = "#0F172A";
inline constexpr const char* kMuted = "#64748B";
inline constexpr const char* kLabel = "#475569";
inline constexpr const char* kLine = "#334155";

QString num(double v);
QString esc(const QString& text);
QString textEl(double x, double y, const QString& s, double size,
               const QString& fill,
               const QString& anchor = QStringLiteral("start"),
               bool bold = false);
QString rectEl(double x, double y, double w, double h, double rx,
               const QString& fill, const QString& stroke, double sw);
QString lineEl(double x1, double y1, double x2, double y2,
               const QString& stroke, double sw);
QString arrowEl(double tipX, double tipY, double dir, const QString& fill);
QString svgOpen(int w, int h);
QString svgClose();

// 연결도/개요 SVG 본문.
QString moduleSvg(const DiagramModel& model);
QString overviewSvg(const DiagramModel& model);

}  // namespace dgdetail
}  // namespace apb_demux
