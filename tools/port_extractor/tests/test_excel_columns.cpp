#include <gtest/gtest.h>
#include <filesystem>
#include <string>
#include <vector>
#include "exporter/ExcelPathGuard.h"
#include "exporter/ExcelWriter.h"

using namespace vpe;
namespace fs = std::filesystem;

TEST(ExcelPathGuard, RejectsPathOver260Chars) {
  std::string err;
  const std::string over = "/out/" + std::string(251, 'a') + ".xlsx";
  EXPECT_FALSE(excelPathLengthOk(over, err));
  EXPECT_NE(err.find("261"), std::string::npos);
  const std::string ok = "/out/" + std::string(250, 'a') + ".xlsx";
  EXPECT_TRUE(excelPathLengthOk(ok, err));
  // UTF-8 바이트가 아닌 문자(코드 포인트) 수로 센다: 한글 130자+확장자도 260 이하.
  std::string korean = "/";
  for (int i = 0; i < 130; ++i) { korean += "\xEA\xB0\x80"; }
  korean += ".xlsx";
  EXPECT_TRUE(excelPathLengthOk(korean, err));
  ExcelBook book;
  EXPECT_FALSE(writeExcelWorkbook("/tmp/" + over, book, err));
  EXPECT_NE(err.find("Excel 저장 경로"), std::string::npos);
}

TEST(ExcelPathGuard, ChecksTemporaryWritePathToo) {
  std::string err;
  const std::string shortPath = "/out/a.xlsx";
  const std::string longTemp = "/out/" + std::string(260, 't') + ".xlsx";
  EXPECT_FALSE(excelWritePathOk(shortPath, longTemp, err));
  EXPECT_NE(err.find("260"), std::string::npos);
  EXPECT_TRUE(excelWritePathOk(shortPath, shortPath, err));
}

TEST(ExcelPortsSheet, WritesSixColumnsWithEmptyTopFields) {
#ifdef VPE_HAS_XLSXWRITER
  const fs::path dir = fs::temp_directory_path() / "vpe_excel_columns_t";
  fs::remove_all(dir);
  fs::create_directories(dir);
  const std::string path = (dir / "top_ports.xlsx").string();
  ModuleInfo m;
  m.name = "top";
  PortInfo p1;
  p1.direction = "input";
  p1.name = "clk";
  p1.bitDepth = 1;
  p1.widthKnown = true;
  PortInfo p2;
  p2.direction = "output";
  p2.name = "data";
  p2.bitDepth = 8;
  p2.widthKnown = true;
  m.ports = {p1, p2};
  ExcelBook book;
  book.modules = {m};
  std::string err;
  ASSERT_TRUE(writeExcelWorkbook(path, book, err)) << err;

  std::vector<std::string> header;
  if (!readPortsSheetRow(path, "Ports", 1, header, err)) {
    GTEST_SKIP() << err;
  }
  ASSERT_EQ(header.size(), 6u);
  EXPECT_EQ(header[0], "Direction");
  EXPECT_EQ(header[1], "Bit Depth");
  EXPECT_EQ(header[2], "Signal Name");
  EXPECT_EQ(header[3], "Top Net Name");
  EXPECT_EQ(header[4], "Top Type");
  EXPECT_EQ(header[5], "Connected To");
  std::vector<std::string> row2;
  ASSERT_TRUE(readPortsSheetRow(path, "Ports", 2, row2, err));
  EXPECT_EQ(row2[0], "input");
  EXPECT_EQ(row2[1], "1");
  EXPECT_EQ(row2[2], "clk");
  EXPECT_EQ(row2[3], "");
  EXPECT_EQ(row2[4], "");
  EXPECT_EQ(row2[5], "");
  fs::remove_all(dir);
#else
  GTEST_SKIP() << "libxlsxwriter가 연결되지 않은 빌드";
#endif
}
