#include "verify/TopBuildCli.h"

namespace top::verify {

TopBuildRun executeTopBuildCli(const QStringList& args) {
  TopBuildRun out;
  const TopBuildOptions opt = parseTopBuildOptions(args);
  if (opt.help) {
    out.exitCode = 0;
    out.output = topBuildUsage();
    return out;
  }
  if (!opt.ok) {
    out.exitCode = 2;
    out.output = "오류: " + opt.error + "\n" + topBuildUsage();
    return out;
  }
  return runTopBuild(opt);
}

}  // namespace top::verify
