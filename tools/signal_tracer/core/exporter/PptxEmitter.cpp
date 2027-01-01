#include "PptxEmitter.h"
#include <filesystem>
#include <fstream>
#include "PptxParts.h"
#include "PptxShapes.h"
#include "ZipWriter.h"

namespace sig {
namespace {

void setErr(std::string* err, const std::string& msg) {
  if (err != nullptr) { *err = msg; }
}

// 인자는 UTF-8 경로다. std::ofstream(const char*)는 Windows에서 ANSI
// 코드페이지로 해석해 한글 %TEMP% 같은 비ASCII 경로를 열지 못하므로,
// fs::path로 넘겨 Windows에서는 wide 경로로 열게 한다.
std::filesystem::path utf8Path(const std::string& path) {
  return std::filesystem::path(std::u8string(path.begin(), path.end()));
}

std::string slidePath(int n) {
  return "ppt/slides/slide" + std::to_string(n);
}

void addStaticParts(ZipWriter& z, int n, const PptxOptions& opt) {
  z.addFile("[Content_Types].xml", pptx::partContentTypes(n));
  z.addFile("_rels/.rels", pptx::partRelsRoot());
  z.addFile("docProps/core.xml", pptx::partCore(opt.title));
  z.addFile("docProps/app.xml", pptx::partApp(n));
  z.addFile("ppt/presentation.xml", pptx::partPresentation(n));
  z.addFile("ppt/_rels/presentation.xml.rels",
            pptx::partPresentationRels(n));
  z.addFile("ppt/presProps.xml", pptx::partPresProps());
  z.addFile("ppt/theme/theme1.xml", pptx::partTheme());
  z.addFile("ppt/slideMasters/slideMaster1.xml", pptx::partSlideMaster());
  z.addFile("ppt/slideMasters/_rels/slideMaster1.xml.rels",
            pptx::partSlideMasterRels());
  z.addFile("ppt/slideLayouts/slideLayout1.xml", pptx::partSlideLayout());
  z.addFile("ppt/slideLayouts/_rels/slideLayout1.xml.rels",
            pptx::partSlideLayoutRels());
}

}  // namespace

// 슬라이드마다 LayoutPlan을 만들어 네이티브 도형 PPTX로 묶는다.
bool writePptx(const std::string& path, const std::vector<SlideSpec>& slides,
               const PptxOptions& opt, std::string* err) {
  int n = static_cast<int>(slides.size());
  ZipWriter z;
  addStaticParts(z, n, opt);
  for (int i = 0; i < n; ++i) {
    SlideSpec spec = slides[i];
    spec.page = i + 1;
    spec.total = n;
    LayoutPlan plan = buildLayout(spec);
    int num = i + 1;
    z.addFile(slidePath(num) + ".xml", pptx::partSlideXml(plan));
    z.addFile("ppt/slides/_rels/slide" + std::to_string(num) + ".xml.rels",
              pptx::partSlideRels());
  }
  std::string bytes = z.finish();
  std::ofstream f(utf8Path(path), std::ios::binary);
  if (!f) {
    setErr(err, "PPTX 파일을 열 수 없음: " + path);
    return false;
  }
  f.write(bytes.data(), static_cast<std::streamsize>(bytes.size()));
  f.flush();
  if (!f.good()) {
    setErr(err, "PPTX 쓰기 실패: " + path);
    return false;
  }
  f.close();
  if (f.fail()) {
    setErr(err, "PPTX 닫기 실패(버퍼 저장 오류): " + path);
    return false;
  }
  return true;
}

}  // namespace sig
