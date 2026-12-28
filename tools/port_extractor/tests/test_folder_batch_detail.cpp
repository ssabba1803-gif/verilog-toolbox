#include "realworld_util.h"
#include "pipeline/FolderBatch.h"

using namespace rw;

TEST(FolderBatchDetail, IncludeDirsWarningsAndErrorFields) {
  const fs::path dir = freshDir("vpe_batch_detail");
  writeFile(dir / "inc" / "defs.vh", "`define W 12\n");
  const std::string ok = writeFile(dir / "ok.v",
      "`include \"defs.vh\"\n"
      "module ok (input [`W-1:0] a);\nendmodule\n");
  const std::string warn = writeFile(dir / "warn.v",
      "`include \"nope.vh\"\n"
      "module warn (input a, output y);\nendmodule\n");
  const std::string bad = writeFile(dir / "bad.v",
      "module bad (input a, output y;\nendmodule\n");
  ExtractConfig cfg;
  cfg.outputDir = (dir / "out").string();
  cfg.extraIncludeDirs = {(dir / "inc").string()};
  SlangFrontend fe;
  const BatchResult res = extractBatch({ok, warn, bad}, cfg, fe,
      (dir / "tmp").string(), "S1");
  ASSERT_TRUE(res.ok);
  EXPECT_EQ(res.success, 2);
  EXPECT_EQ(res.failed, 1);
  ASSERT_EQ(res.items.size(), 3u);
  EXPECT_TRUE(res.items[0].ok);
  EXPECT_EQ(res.items[0].moduleName, "ok");
  EXPECT_EQ(res.items[0].warningCount, 0);
  EXPECT_TRUE(res.items[1].ok);
  EXPECT_GT(res.items[1].warningCount, 0);
  EXPECT_EQ(res.items[1].warningCode, "vpe-include-missing");
  EXPECT_FALSE(res.items[1].warningSnippet.empty());
  EXPECT_FALSE(res.items[2].ok);
  EXPECT_GT(res.items[2].line, 0);
  EXPECT_GT(res.items[2].column, 0);
  EXPECT_FALSE(res.items[2].snippet.empty());
  EXPECT_FALSE(res.items[2].hint.empty());
  fs::remove_all(dir);
}
