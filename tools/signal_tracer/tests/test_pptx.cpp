#include <gtest/gtest.h>
#include <regex>
#include <set>
#include <string>
#include <vector>
#include "TestUtil.h"
#include "PptxUtil.h"
#include "DemoGraph.h"
#include "../core/tracer/SignalTracer.h"
#include "../core/exporter/PptxEmitter.h"
#include "../core/exporter/PptxParts.h"
#include "../core/exporter/PptxShapes.h"
#include "../core/exporter/ZipWriter.h"

using namespace sig;

TEST(Zip, Crc32KnownVectors) {
  EXPECT_EQ(crc32Of("123456789"), 0xCBF43926u);
  EXPECT_EQ(crc32Of(""), 0u);
  ZipWriter z;
  z.addFile("a.txt", "hello");
  z.addFile("dir/b.txt", "world");
  std::string bytes = z.finish();
  EXPECT_EQ(z.entryCount(), 2u);
  EXPECT_EQ(bytes.rfind("PK\x03\x04", 0), 0u);
}

TEST(Pptx, WritesZipPackageWithRequiredParts) {
  std::vector<SlideSpec> slides = pptxutil::demoSlides();
  PptxOptions opt;
  opt.title = "Test Signal Trace";
  std::string err;
  std::string path = pptxutil::outPath("test_demo.pptx");
  ASSERT_TRUE(writePptx(path, slides, opt, &err)) << err;
  std::string bytes = pptxutil::readAll(path);
  ASSERT_GT(bytes.size(), 2000u);
  EXPECT_EQ(bytes.rfind("PK\x03\x04", 0), 0u);
  const char* parts[] = {
      "[Content_Types].xml", "_rels/.rels", "docProps/core.xml",
      "docProps/app.xml", "ppt/presentation.xml",
      "ppt/_rels/presentation.xml.rels", "ppt/presProps.xml",
      "ppt/theme/theme1.xml", "ppt/slideMasters/slideMaster1.xml",
      "ppt/slideLayouts/slideLayout1.xml",
      "ppt/slides/slide1.xml", "ppt/slides/slide6.xml"};
  for (const char* p : parts) {
    EXPECT_NE(bytes.find(p), std::string::npos) << p;
  }
}

TEST(Pptx, WritesToNonAsciiUtf8Path) {
  // 한글 %TEMP%처럼 비ASCII 경로에도 PPTX를 열고 쓸 수 있어야 한다.
  const std::string dir = pptxutil::outPath(std::string("pptx_한글_경로"));
  std::filesystem::create_directories(pptxutil::utf8Path(dir));
  const std::string path = dir + "/신호_연결도.pptx";
  std::vector<SlideSpec> slides = pptxutil::demoSlides();
  PptxOptions opt;
  opt.title = "Non-ASCII Path";
  std::string err;
  ASSERT_TRUE(writePptx(path, slides, opt, &err)) << err;
  const std::string bytes = pptxutil::readAll(path);
  ASSERT_GT(bytes.size(), 2000u);
  EXPECT_EQ(bytes.rfind("PK\x03\x04", 0), 0u);
  std::error_code ec;
  std::filesystem::remove_all(pptxutil::utf8Path(dir), ec);
}

TEST(Pptx, SlideXmlHasEditableShapesAndUniqueIds) {
  DesignGraph g = demo::buildDemoGraph();
  LayoutPlan plan =
      buildLayout(testutil::specOf(traceSignal(g, "irq_pending")));
  size_t rects = 0;
  size_t lines = 0;
  size_t texts = 0;
  for (const LItem& it : plan.items) {
    if (it.kind == LKind::Rect) { ++rects; }
    if (it.kind == LKind::Line) { ++lines; }
    if (it.kind == LKind::Text) { ++texts; }
  }
  std::string xml = pptx::partSlideXml(plan);
  EXPECT_EQ(pptxutil::countOf(xml, "<p:sp>"), rects + texts);
  EXPECT_EQ(pptxutil::countOf(xml, "<p:cxnSp>"), lines);
  EXPECT_NE(xml.find("<p:txBody>"), std::string::npos);
  std::regex idRe("<p:cNvPr id=\"(\\d+)\" name=\"([^\"]*)\"");
  std::set<std::string> ids;
  std::set<std::string> names;
  size_t total = 0;
  auto it = std::sregex_iterator(xml.begin(), xml.end(), idRe);
  for (; it != std::sregex_iterator(); ++it) {
    ids.insert((*it)[1].str());
    names.insert((*it)[2].str());
    ++total;
  }
  EXPECT_EQ(total, rects + texts + lines + 1);
  EXPECT_EQ(ids.size(), total);
  EXPECT_EQ(names.size(), total);
}
