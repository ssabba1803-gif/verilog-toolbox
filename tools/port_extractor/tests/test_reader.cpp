#include <gtest/gtest.h>
#include <filesystem>
#include <fstream>
#include <string>
#include "file_guard/TextFile.h"
#include "reader/EncodingDetector.h"
#include "reader/SourceReader.h"

using namespace vpe;
namespace fs = std::filesystem;

namespace {
fs::path freshDir(const std::string& name) {
  fs::path dir = fs::temp_directory_path() / name;
  fs::remove_all(dir);
  fs::create_directories(dir);
  return dir;
}

void writeBytes(const fs::path& p, const std::string& text) {
  std::ofstream f(p, std::ios::binary);
  f.write(text.data(), static_cast<std::streamsize>(text.size()));
}
}  // namespace

TEST(EncodingDetector, Utf8AndBom) {
  EXPECT_EQ(detectEncoding("module top; endmodule\n"),
            EncodingKind::Utf8);
  std::string bom("\xEF\xBB\xBFmodule a;");
  EXPECT_EQ(detectEncoding(bom), EncodingKind::Utf8Bom);
  EXPECT_EQ(stripUtf8Bom(bom), "module a;");
}

TEST(EncodingDetector, Cp949) {
  std::string s = "// ";
  s.push_back(static_cast<char>(0xC7));
  s.push_back(static_cast<char>(0xD1));
  EXPECT_FALSE(isValidUtf8(s));
  EXPECT_TRUE(looksLikeCp949(s));
  EXPECT_EQ(detectEncoding(s), EncodingKind::Cp949);
}

TEST(EncodingDetector, UnknownBytes) {
  std::string s;
  s.push_back(static_cast<char>(0xFF));
  s.push_back(static_cast<char>(0xFE));
  s.push_back(static_cast<char>(0xC0));
  EXPECT_EQ(detectEncoding(s), EncodingKind::Unknown);
}

TEST(EncodingDetector, RejectsOverlongAndSurrogateBytes) {
  const std::string overlong("\xC0\xAF", 2);
  EXPECT_FALSE(isValidUtf8(overlong));
  const std::string longForm("\xE0\x80\xAF", 3);
  EXPECT_FALSE(isValidUtf8(longForm));
  const std::string surrogate("\xED\xA0\x80", 3);
  EXPECT_FALSE(isValidUtf8(surrogate));
  const std::string tooHigh("\xF4\x90\x80\x80", 4);
  EXPECT_FALSE(isValidUtf8(tooHigh));
  EXPECT_TRUE(isValidUtf8("\xEA\xB5\xAD\xEC\x96\xB4"));  // 한글 2음절
  EXPECT_TRUE(isValidUtf8("\xF0\x9F\x98\x80"));        // 이모지
}

TEST(SourceReader, CappedReadStopsAtLimitPlusOne) {
  const fs::path dir = freshDir("vpe_reader_cap");
  const std::string small = (dir / "small.v").string();
  writeBytes(small, "0123456789");
  std::string out;
  EXPECT_EQ(readFileCapped(small, 10, out), ReadResult::Ok);
  EXPECT_EQ(out, "0123456789");
  EXPECT_EQ(readFileCapped(small, 9, out), ReadResult::TooLarge);
  EXPECT_TRUE(out.empty());
  EXPECT_EQ(readFileCapped(small, 4, out), ReadResult::TooLarge);
  EXPECT_TRUE(out.empty());
  EXPECT_EQ(readFileCapped((dir / "missing.v").string(), 10, out),
            ReadResult::OpenFailed);
  fs::remove_all(dir);
}

TEST(SourceReader, RejectsSourceOverMaxBytes) {
  const fs::path dir = freshDir("vpe_reader_big");
  const std::string big = (dir / "huge.v").string();
  writeBytes(big, "module huge; endmodule\n");
  // 실제 디스크를 채우지 않고 한도+1바이트짜리 희소 파일을 만든다.
  fs::resize_file(big, kMaxSourceBytes + 1);
  SourceText st = readSourceText(big);
  EXPECT_FALSE(st.ok);
  EXPECT_NE(st.error.find("너무 큽니다"), std::string::npos);
  std::string bytes;
  EXPECT_FALSE(readAllBytes(big, bytes));
  // 한도와 같은 크기는 읽는다(경계값).
  fs::resize_file(big, kMaxSourceBytes);
  EXPECT_EQ(readFileCapped(big, kMaxSourceBytes, bytes), ReadResult::Ok);
  EXPECT_EQ(bytes.size(), kMaxSourceBytes);
  fs::remove_all(dir);
}
