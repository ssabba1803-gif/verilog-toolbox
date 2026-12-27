#include "LayoutPlan.h"

namespace sig {

void LayoutPlan::addRect(double x, double y, double w, double h, double rx,
                         const std::string& fill, const std::string& stroke,
                         double strokeW, bool dash) {
  LItem it;
  it.kind = LKind::Rect;
  it.rect = LRect{x, y, w, h, rx, fill, stroke, strokeW, dash};
  items.push_back(it);
}

void LayoutPlan::addLine(double x1, double y1, double x2, double y2,
                         const std::string& stroke, double width,
                         bool dash, bool arrowEnd) {
  LItem it;
  it.kind = LKind::Line;
  it.line = LLine{x1, y1, x2, y2, stroke, width, dash, arrowEnd};
  items.push_back(it);
}

void LayoutPlan::addText(double x, double y, double w, double h,
                         const std::string& text, double size, bool bold,
                         const std::string& color, LAlign align) {
  LItem it;
  it.kind = LKind::Text;
  it.text = LText{x, y, w, h, text, size, bold, color, align};
  items.push_back(it);
}

}  // namespace sig
