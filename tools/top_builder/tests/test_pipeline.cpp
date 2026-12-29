#include <gtest/gtest.h>
#include <QString>
#include "builder/ParallelBuild.h"
#include "builder/TopBuilder.h"

TEST(TopPipelineCore, ParallelBuildMatchesSequential) {
#ifndef TOP_HAS_OPENXLSX_TEST
  GTEST_SKIP() << "OpenXLSX가 연결되지 않은 빌드";
#else
  const QString dir = QString::fromUtf8(TOP_FIXTURE_DIR) + "/concat_roundtrip";
  const top::BuildResult seq = top::buildFromFolder(dir, "top");
  top::ParallelReadStats st;
  const top::BuildResult par =
      top::buildFromFolderParallel(dir, "top", {}, {}, nullptr, &st);
  EXPECT_TRUE(seq.ok);
  EXPECT_TRUE(par.ok);
  EXPECT_EQ(par.code, seq.code);
  EXPECT_EQ(par.modules.size(), seq.modules.size());
  EXPECT_EQ(par.nets.size(), seq.nets.size());
  EXPECT_EQ(static_cast<int>(par.errors.size()),
            static_cast<int>(seq.errors.size()));
  EXPECT_GE(st.fileCount, 2);
  EXPECT_GE(st.threadCount, 2);
  EXPECT_FALSE(st.cancelled);
#endif
}

TEST(TopPipelineCore, ParallelBuildHonorsCancelFlag) {
#ifndef TOP_HAS_OPENXLSX_TEST
  GTEST_SKIP() << "OpenXLSX가 연결되지 않은 빌드";
#else
  const QString dir = QString::fromUtf8(TOP_FIXTURE_DIR) + "/concat_roundtrip";
  top::CancelFlag flag{true};
  top::ParallelReadStats st;
  const top::BuildResult r =
      top::buildFromFolderParallel(dir, "top", {}, {}, &flag, &st);
  EXPECT_TRUE(st.cancelled);
  EXPECT_FALSE(r.ok);
#endif
}
