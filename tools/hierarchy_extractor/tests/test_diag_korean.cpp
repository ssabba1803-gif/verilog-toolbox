#include "TestHarness.h"
#include "report/ReportBook.h"

HV_TEST(SyntaxReportKoreanHint) {
  const hv::SyntaxReport bad =
      hv::runFolderSyntaxCheck(hvtest::folderConfig("syntax_err"));
  ctx.check(bad.text.find("expected ';'") != std::string::npos,
            "keeps English original message");
  ctx.check(bad.text.find("쉬운 설명") != std::string::npos,
            "adds Korean hint label");
  ctx.check(bad.text.find("문법이 맞지 않습니다") != std::string::npos,
            "adds Korean cause phrase");
  const hv::SyntaxReport good =
      hv::runFolderSyntaxCheck(hvtest::folderConfig("basic_hier"));
  ctx.check(good.text.find("쉬운 설명") == std::string::npos,
            "clean report stays unchanged");
}

HV_TEST(SummarySheetKoreanHint) {
  const hv::HierarchyResult r =
      hv::extractHierarchy(hvtest::folderConfig("syntax_err"));
  const hv::ReportBook book = hv::buildReportBook(r);
  bool hasHint = false;
  bool hasEnglish = false;
  for (const auto& row : book.sheets[2].rows) {
    if (row.size() < 3) { continue; }
    if (row[2].find("쉬운 설명") != std::string::npos) { hasHint = true; }
    if (row[2].find("expected") != std::string::npos) { hasEnglish = true; }
  }
  ctx.check(hasHint, "summary diagnostic row has Korean hint");
  ctx.check(hasEnglish, "summary diagnostic row keeps English text");
}
