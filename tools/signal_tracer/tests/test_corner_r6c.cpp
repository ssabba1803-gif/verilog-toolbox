#include <gtest/gtest.h>
#include <QXmlStreamReader>
#include <string>
#include "TestUtil.h"
#include "TestGraphs.h"
#include "TestFan.h"
#include "LayoutCheck.h"
#include "PptxUtil.h"
#include "tracer/SignalTracer.h"
#include "exporter/SvgEmitter.h"
#include "exporter/PptxParts.h"

using namespace sig;

namespace {
bool xmlOk(const QString& text) {
  QXmlStreamReader reader(text);
  while (!reader.atEnd()) { reader.readNext(); }
  return !reader.hasError();
}
}  // namespace

TEST(TracerCornerR6C, ManyLoadsStayInsideCanvas) {
  DesignGraph g = testutil::manyLoadsGraph(60);
  const TraceResult r = traceSignal(g, "fan_sig");
  const LayoutPlan plan = buildLayout(testutil::specOf(r));
  for (const LItem& it : plan.items) {
    if (it.kind == LKind::Rect) {
      EXPECT_TRUE(layoutcheck::rectInside(it.rect));
    }
    if (it.kind == LKind::Text) {
      EXPECT_TRUE(layoutcheck::textInside(it.text));
    }
    if (it.kind == LKind::Line) {
      EXPECT_TRUE(layoutcheck::lineInside(it.line));
    }
  }
  EXPECT_TRUE(layoutcheck::hasText(plan, "+56건 더 (요약표)"));
  EXPECT_TRUE(layoutcheck::hasText(plan, "외 57건 더 (총 61건)"));
  EXPECT_TRUE(xmlOk(QString::fromStdString(emitSvg(testutil::specOf(r)))));
}

TEST(TracerCornerR6C, SvgAndPptxXmlEscapeHostileNames) {
  DesignGraph g = testutil::escapeGraph();
  const TraceResult r = traceSignal(g, "sig<&>\"'");
  const QString svg = QString::fromStdString(emitSvg(testutil::specOf(r)));
  EXPECT_TRUE(xmlOk(svg));
  const QString slide = QString::fromStdString(
      pptx::partSlideXml(buildLayout(testutil::specOf(r))));
  EXPECT_TRUE(xmlOk(slide));
  EXPECT_NE(slide.indexOf("<a:t xml:space=\"preserve\">sig&lt;&amp;&gt;"),
            -1);
  EXPECT_EQ(slide.indexOf(QChar(0x01)), -1);
  PptxOptions opt;
  opt.title = "T<&>\"'";
  EXPECT_TRUE(xmlOk(QString::fromStdString(pptx::partCore(opt.title))));
}
