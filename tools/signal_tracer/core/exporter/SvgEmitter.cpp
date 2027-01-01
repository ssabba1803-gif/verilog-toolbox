#include "SvgEmitter.h"
#include <filesystem>
#include <fstream>
#include <sstream>
#include "SvgPrimitives.h"

namespace sig {
namespace {

void setErr(std::string* err, const std::string& msg) {
  if (err != nullptr) { *err = msg; }
}

// 인자는 UTF-8 경로다. Windows에서 비ASCII 경로도 열도록 fs::path로 넘긴다.
std::filesystem::path utf8Path(const std::string& path) {
  return std::filesystem::path(std::u8string(path.begin(), path.end()));
}

}  // namespace

// 기본 요소(rect/line/path/text)만 쓰는 4:3(1280x960) SVG 문자열.
std::string emitSvgPlan(const LayoutPlan& plan) {
  std::ostringstream o;
  o << "<?xml version=\"1.0\" encoding=\"UTF-8\"?>\n"
    << "<svg xmlns=\"http://www.w3.org/2000/svg\" width=\"1280\" "
       "height=\"960\" viewBox=\"0 0 720 540\">\n";
  for (const LItem& it : plan.items) {
    if (it.kind == LKind::Rect) { svgdetail::emitRect(o, it.rect); }
    if (it.kind == LKind::Line) { svgdetail::emitLine(o, it.line); }
    if (it.kind == LKind::Text) { svgdetail::emitText(o, it.text); }
  }
  o << "</svg>\n";
  return o.str();
}

std::string emitSvg(const SlideSpec& spec) {
  return emitSvgPlan(buildLayout(spec));
}

bool writeSvgFile(const std::string& path, const SlideSpec& spec,
                  std::string* err) {
  std::ofstream f(utf8Path(path), std::ios::binary);
  if (!f) {
    setErr(err, "SVG 파일을 열 수 없음: " + path);
    return false;
  }
  f << emitSvg(spec);
  f.flush();
  if (!f.good()) {
    setErr(err, "SVG 쓰기 실패: " + path);
    return false;
  }
  f.close();
  if (f.fail()) {
    setErr(err, "SVG 닫기 실패(버퍼 저장 오류): " + path);
    return false;
  }
  return true;
}

}  // namespace sig
