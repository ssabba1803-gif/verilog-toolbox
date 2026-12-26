#include <gtest/gtest.h>
#include <filesystem>
#include <string>
#include <vector>
#include "exporter/PreviousReader.h"
#include "file_guard/TextFile.h"

using namespace vpe;

namespace {
std::string fixturePath(const char* name) {
  return std::string(VPE_FIXTURE_DIR) + "/" + name;
}
}  // namespace

TEST(PreviousCap, CapValueIsTwentyThousand) {
  EXPECT_EQ(kPreviousReadRowCap, 20000u);
}

TEST(PreviousCap, RejectsPortsSheetBeyondRowCap) {
  std::vector<PreviousPort> out;
  std::string err;
  EXPECT_FALSE(readPreviousWorkbook(
      fixturePath("prev_cap_portsheet.xlsx"), out, err));
  EXPECT_NE(err.find("Ports"), std::string::npos) << err;
  EXPECT_NE(err.find("20000"), std::string::npos) << err;
  EXPECT_NE(err.find("20001"), std::string::npos) << err;
  EXPECT_TRUE(out.empty());
}

TEST(PreviousCap, RejectsDetailsSheetBeyondRowCap) {
  std::vector<PreviousPort> out;
  std::string err;
  EXPECT_FALSE(readPreviousWorkbook(
      fixturePath("prev_cap_details.xlsx"), out, err));
  EXPECT_NE(err.find("Details"), std::string::npos) << err;
  EXPECT_NE(err.find("20000"), std::string::npos) << err;
  EXPECT_NE(err.find("20001"), std::string::npos) << err;
  EXPECT_TRUE(out.empty());
}

TEST(PreviousCap, AcceptsSheetExactlyAtRowCap) {
  std::vector<PreviousPort> out;
  std::string err;
  EXPECT_TRUE(readPreviousWorkbook(
      fixturePath("prev_cap_atlimit.xlsx"), out, err)) << err;
  ASSERT_EQ(out.size(), 2u);
  EXPECT_EQ(out[0].name, "clk");
  EXPECT_EQ(out[1].name, "q");
}

TEST(PreviousCap, IgnoresFarColumnsBeyondUsedRange) {
  std::vector<PreviousPort> out;
  std::string err;
  ASSERT_TRUE(readPreviousWorkbook(
      fixturePath("prev_widecol.xlsx"), out, err)) << err;
  ASSERT_EQ(out.size(), 2u);
  EXPECT_EQ(out[0].name, "d");
  EXPECT_EQ(out[0].bitDepth, "8");
  EXPECT_EQ(out[1].name, "q");
}

TEST(PreviousCap, ReadsLegacyDescriptionColumn) {
  std::vector<PreviousPort> out;
  std::string err;
  ASSERT_TRUE(readPreviousWorkbook(fixturePath("prev_desc.xlsx"), out, err));
  ASSERT_EQ(out.size(), 2u);
  EXPECT_EQ(out[0].name + ":" + out[0].description, "d:data in");
  EXPECT_EQ(out[1].name + ":" + out[1].description, "q:data out");
}

TEST(PreviousCap, CorruptWorkbookReturnsError) {
  const std::filesystem::path dir =
      std::filesystem::temp_directory_path() / "vpe_prev_corrupt";
  std::filesystem::remove_all(dir);
  std::filesystem::create_directories(dir);
  const std::string zero = (dir / "zero.xlsx").string();
  const std::string text = (dir / "text.xlsx").string();
  writeAllBytes(zero, std::string());
  writeAllBytes(text, "not a zip archive");
  for (const std::string& p : {zero, text}) {
    std::vector<PreviousPort> out;
    std::string err;
    EXPECT_FALSE(readPreviousWorkbook(p, out, err)) << p;
    EXPECT_FALSE(err.empty()) << p;
    EXPECT_TRUE(out.empty()) << p;
  }
  std::filesystem::remove_all(dir);
}
