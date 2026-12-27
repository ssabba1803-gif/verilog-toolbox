#include "TestHarness.h"
#include "scan/FilelistParser.h"

HV_TEST(UnconnectedFiles) {
  const hv::HierarchyResult amb =
      hv::extractHierarchy(hvtest::folderConfig("unconnected_files"));
  ctx.check(amb.ok && amb.selectedTop.empty(), "ambiguous auto top");
  ctx.check(amb.topCandidates.size() == 2, "2 top candidates");
  ctx.check(hvtest::hasItem(amb.topCandidates, "top"), "top candidate");
  ctx.check(hvtest::hasItem(amb.topCandidates, "unused_mod"),
            "unused_mod candidate");
  ctx.check(amb.nodes.empty(), "no nodes when ambiguous");

  const hv::HierarchyResult r = hv::extractHierarchy(
      hvtest::folderConfig("unconnected_files", "top"));
  ctx.check(r.ok && r.selectedTop == "top", "ok explicit top");
  ctx.check(r.nodes.size() == 3, "3 nodes extracted");
  ctx.check(hvtest::hasNode(r, "top.u_a.u_b"), "used_b nested");
  ctx.check(hvtest::hasItem(r.usedFiles, "top.sv"), "used top.sv");
  ctx.check(hvtest::hasItem(r.usedFiles, "used_a.sv"), "used used_a.sv");
  ctx.check(hvtest::hasItem(r.usedFiles, "used_b.sv"), "used used_b.sv");
  ctx.check(!hvtest::hasItem(r.usedFiles, "unused_mod.sv"),
            "unused not used");
  ctx.check(r.usedFiles.size() == 3, "3 used files");
  ctx.check(hvtest::hasItem(r.usedHeaders, "inc/used_defs.vh"),
            "used header detected");
  ctx.check(r.usedHeaders.size() == 1, "1 used header");
  ctx.check(hvtest::hasUnconnected(r, "unused_mod.sv", "미사용"),
            "unused_mod.sv reason");
  ctx.check(hvtest::hasUnconnected(r, "unused_header.vh", "미사용"),
            "unused header reason");
  ctx.check(r.unconnected.size() == 2, "2 unconnected entries");
  ctx.check(hvtest::hasItem(r.unusedModules, "unused_mod"),
            "unused module listed");
  ctx.check(r.diagnostics.empty(), "no diagnostics");
  for (const auto& f : r.unconnected) {
    if (f.path == "unused_mod.sv") {
      ctx.check(f.modules == "unused_mod", "modules in file");
      ctx.check(f.sizeBytes > 0 && !f.mtime.empty(), "size mtime");
    }
  }
}

HV_TEST(FilelistInput) {
  hv::FilelistData data;
  std::string err;
  const std::string fpath = hvtest::caseDir("unconnected_files") +
                            "/filelist.f";
  const bool parsed = hv::parseFilelist(fpath, data, err);
  ctx.check(parsed, "parse filelist ok: " + err);
  ctx.check(data.files.size() == 4, "4 files in filelist");
  ctx.check(data.includeDirs.size() == 1, "1 incdir in filelist");
  ctx.check(data.defines.count("DUMMY_DEF") == 1, "define parsed");
  ctx.check(data.defines["DUMMY_DEF"] == "1", "define value");

  hv::ScanConfig cfg;
  cfg.inputs = {fpath};
  cfg.topModule = "top";
  const hv::HierarchyResult r = hv::extractHierarchy(cfg);
  ctx.check(r.ok && r.selectedTop == "top", "filelist extract ok");
  ctx.check(r.nodes.size() == 3, "filelist 3 nodes");
  ctx.check(r.usedFiles.size() == 3, "filelist 3 used files");
  ctx.check(hvtest::hasUnconnected(r, "unused_mod.sv", "미사용"),
            "filelist unconnected unused");
  ctx.check(hvtest::hasUnconnected(r, "unused_header.vh", "미사용"),
            "filelist unused header");
  ctx.check(r.rootDir == hvtest::caseDir("unconnected_files"),
            "root dir is filelist folder");
}

HV_TEST(ExcludedFileReason) {
  hv::ScanConfig cfg = hvtest::folderConfig("unconnected_files", "top");
  cfg.excludes.push_back("unused_mod.sv");
  const hv::HierarchyResult r = hv::extractHierarchy(cfg);
  ctx.check(r.ok && r.nodes.size() == 3, "excluded still extracts");
  ctx.check(hvtest::hasUnconnected(r, "unused_mod.sv", "제외됨"),
            "excluded reason");
  ctx.check(!hvtest::hasItem(r.unusedModules, "unused_mod"),
            "excluded file not compiled");
}
