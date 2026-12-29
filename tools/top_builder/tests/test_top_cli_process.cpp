#include <gtest/gtest.h>
#ifdef TOP_CLI_AVAILABLE
#include "top_cli_util.h"

TEST(TopCliProcess, RunsExecutableAndReturnsExitCodes) {
  const std::filesystem::path exe = cliutil::findTopCli();
  ASSERT_FALSE(exe.empty()) << "top_build 실행 파일을 찾지 못했습니다.";
  EXPECT_EQ(cliutil::runCli(exe, "--help"), 0);
  EXPECT_EQ(cliutil::runCli(exe, "--verify"), 2);
}
#endif
