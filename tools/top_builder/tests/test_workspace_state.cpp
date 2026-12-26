#include <gtest/gtest.h>
#include "../../../shared/WorkspaceState.h"

TEST(WorkspaceState, RoundTripKeepsAllFields) {
  toolbox::WorkspaceState s;
  s.topFolder = "/work/rtl/su_folder";
  s.topName = "soc_top";
  s.apbExcelPath = "/work/rtl/apb_map.xlsx";
  s.apbModuleName = "my_regs";
  s.apbSimEnabled = true;
  s.vpeInputPath = "/work/rtl/top.v";
  const QByteArray json = toolbox::workspaceToJson(s);
  EXPECT_TRUE(json.contains("\"version\": 1"));
  EXPECT_TRUE(json.contains("\"simEnabled\": true"));
  toolbox::WorkspaceState back;
  QString error;
  ASSERT_TRUE(toolbox::workspaceFromJson(json, back, error)) <<
      error.toStdString();
  EXPECT_EQ(back.topFolder, s.topFolder);
  EXPECT_EQ(back.topName, s.topName);
  EXPECT_EQ(back.apbExcelPath, s.apbExcelPath);
  EXPECT_EQ(back.apbModuleName, s.apbModuleName);
  EXPECT_TRUE(back.apbSimEnabled);
  EXPECT_EQ(back.vpeInputPath, s.vpeInputPath);
}

TEST(WorkspaceState, DefaultsKeepSimulationOff) {
  toolbox::WorkspaceState s;
  EXPECT_FALSE(s.apbSimEnabled);
  const QByteArray json = toolbox::workspaceToJson(s);
  toolbox::WorkspaceState back;
  QString error;
  ASSERT_TRUE(toolbox::workspaceFromJson(json, back, error));
  EXPECT_FALSE(back.apbSimEnabled);
  EXPECT_EQ(back.topName, QString("top"));
  EXPECT_EQ(back.apbModuleName, QString("apb_reg_map"));
}

TEST(WorkspaceState, CorruptJsonReportsClearError) {
  toolbox::WorkspaceState out;
  QString error;
  EXPECT_FALSE(toolbox::workspaceFromJson("{ not json", out, error));
  EXPECT_TRUE(error.contains("JSON을 읽을 수 없습니다"));
  error.clear();
  EXPECT_FALSE(toolbox::workspaceFromJson("[1, 2, 3]", out, error));
  EXPECT_TRUE(error.contains("JSON 객체가 아님"));
  error.clear();
  EXPECT_FALSE(toolbox::workspaceFromJson("", out, error));
  EXPECT_FALSE(error.isEmpty());
}

TEST(WorkspaceState, UnsupportedVersionAndWrongTypesAreSafe) {
  toolbox::WorkspaceState out;
  QString error;
  EXPECT_FALSE(toolbox::workspaceFromJson(
      "{\"version\": 99, \"topBuilder\": {}}", out, error));
  EXPECT_TRUE(error.contains("버전"));
  error.clear();
  const QByteArray odd =
      "{\"version\": 1, \"topBuilder\": 3, \"apbReg\": {\"simEnabled\": 7}}";
  ASSERT_TRUE(toolbox::workspaceFromJson(odd, out, error));
  EXPECT_TRUE(out.topFolder.isEmpty());
  EXPECT_FALSE(out.apbSimEnabled);
  EXPECT_EQ(out.topName, QString("top"));
}

TEST(WorkspaceState, VersionMustBeWholeNumberOne) {
  toolbox::WorkspaceState out;
  QString error;
  const char* bad[] = {"{\"version\":\"2\"}", "{\"version\":\"1\"}",
                       "{\"version\":1.5}", "{\"version\":null}",
                       "{\"version\":true}", "{\"version\":[1]}"};
  for (const char* text : bad) {
    error.clear();
    EXPECT_FALSE(toolbox::workspaceFromJson(text, out, error)) << text;
    EXPECT_TRUE(error.contains("버전")) << text;
  }
  error.clear();
  EXPECT_TRUE(toolbox::workspaceFromJson("{\"version\": 1.0}", out, error));
  EXPECT_TRUE(toolbox::workspaceFromJson("{}", out, error));
  EXPECT_FALSE(toolbox::workspaceFromJson("{\"version\": 2.0}", out, error));
  EXPECT_TRUE(error.contains("지원하지 않는 작업 파일 버전"));
}
