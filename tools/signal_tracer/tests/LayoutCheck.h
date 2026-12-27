#pragma once
#include <string>
#include "../core/exporter/LayoutPlan.h"

namespace layoutcheck {

inline bool rectInside(const sig::LRect& r) {
  if (r.x < -0.01 || r.y < -0.01) { return false; }
  if (r.w < 0 || r.h < 0) { return false; }
  if (r.x + r.w > 720.01 || r.y + r.h > 540.01) { return false; }
  return true;
}

inline bool textInside(const sig::LText& t) {
  if (t.x < -0.01 || t.y < -0.01) { return false; }
  if (t.x + t.w > 720.01 || t.y + t.h > 540.01) { return false; }
  return true;
}

inline bool lineInside(const sig::LLine& l) {
  if (l.x1 < -0.01 || l.x2 < -0.01) { return false; }
  if (l.x1 > 720.01 || l.x2 > 720.01) { return false; }
  if (l.y1 < -0.01 || l.y2 < -0.01) { return false; }
  if (l.y1 > 540.01 || l.y2 > 540.01) { return false; }
  return true;
}

inline bool hasText(const sig::LayoutPlan& plan, const std::string& needle) {
  for (const sig::LItem& it : plan.items) {
    if (it.kind != sig::LKind::Text) { continue; }
    if (it.text.text.find(needle) != std::string::npos) { return true; }
  }
  return false;
}

}  // namespace layoutcheck
