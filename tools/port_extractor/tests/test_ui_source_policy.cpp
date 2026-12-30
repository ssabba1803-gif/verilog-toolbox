#include <gtest/gtest.h>
#include <filesystem>
#include <fstream>
#include <sstream>
#include <string>

namespace {
namespace fs = std::filesystem;
std::string readText(const fs::path& p) {
  std::ifstream in(p, std::ios::binary);
  std::stringstream ss;
  ss << in.rdbuf();
  return ss.str();
}
fs::path qmlDir() { return fs::path(VPE_SOURCE_DIR) / "ui" / "qml"; }
}  // namespace

TEST(UiSourcePolicy, SettingsButtonAndDialogRemoved) {
  const std::string header = readText(qmlDir() / "VpeHeader.qml");
  EXPECT_EQ(header.find("text: \"설정\""), std::string::npos);
  EXPECT_EQ(header.find("settingsRequested"), std::string::npos);
  EXPECT_FALSE(fs::exists(qmlDir() / "SettingsDialog.qml"));
  EXPECT_FALSE(fs::exists(qmlDir() / "SettingsAdvanced.qml"));
  const std::string page = readText(qmlDir() / "PortExtractorPage.qml");
  EXPECT_EQ(page.find("SettingsDialog"), std::string::npos);
  EXPECT_EQ(page.find("settingsOpen"), std::string::npos);
}

TEST(UiSourcePolicy, DropAndSavePathEditingPresent) {
  const std::string header = readText(qmlDir() / "VpeHeader.qml");
  EXPECT_NE(header.find("SavePathField"), std::string::npos);
  EXPECT_NE(header.find("setOutputDir"), std::string::npos);
  EXPECT_NE(header.find("setSaveDir"), std::string::npos);
  const std::string field = readText(qmlDir() / "SavePathField.qml");
  EXPECT_NE(field.find("Excel 저장 폴더 선택"), std::string::npos);
  EXPECT_NE(field.find("dirDialog.open()"), std::string::npos);
  const std::string page = readText(qmlDir() / "PortExtractorPage.qml");
  EXPECT_NE(page.find("DropArea"), std::string::npos);
  EXPECT_NE(page.find("portExtractor.dropPath"), std::string::npos);
  const std::string card = readText(qmlDir() / "DropCard.qml");
  EXPECT_EQ(card.find("DropArea"), std::string::npos);
}
