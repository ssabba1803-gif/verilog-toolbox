#pragma once
#include <string>
#include <vector>

namespace sig {

// 4:3 슬라이드 한 장(720 x 540 pt 기준)의 그리기 명령 목록.
// SVG와 PPTX가 같은 좌표계(coordinate)를 그대로 공유한다.
enum class LKind { Rect, Line, Text };
enum class LAlign { Left, Center, Right };

struct LRect {
  double x = 0, y = 0, w = 0, h = 0, rx = 0;
  std::string fill;    // "" = 없음
  std::string stroke;  // "" = 없음
  double strokeW = 1;
  bool dash = false;
};

struct LText {
  double x = 0, y = 0, w = 0, h = 0;  // 텍스트 상자
  std::string text;
  double size = 10;  // 글자 크기(pt)
  bool bold = false;
  std::string color = "#1E293B";
  LAlign align = LAlign::Left;
};

struct LLine {
  double x1 = 0, y1 = 0, x2 = 0, y2 = 0;
  std::string stroke = "#8B5CF6";
  double width = 1.5;
  bool dash = false;
  bool arrowEnd = false;
};

struct LItem {
  LKind kind = LKind::Rect;
  LRect rect;
  LLine line;
  LText text;
};

struct LayoutPlan {
  std::vector<LItem> items;
  void addRect(double x, double y, double w, double h, double rx,
               const std::string& fill, const std::string& stroke,
               double strokeW, bool dash = false);
  void addLine(double x1, double y1, double x2, double y2,
               const std::string& stroke, double width,
               bool dash = false, bool arrowEnd = false);
  void addText(double x, double y, double w, double h,
               const std::string& text, double size, bool bold,
               const std::string& color, LAlign align = LAlign::Left);
};

}  // namespace sig
