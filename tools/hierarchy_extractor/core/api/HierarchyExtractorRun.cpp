#include "HierarchyExtractor.h"
#include "HierProgress.h"
#include "HierarchyExtractorInternal.h"
#include "../frontend/SlangRun.h"
#include "../scan/FolderScanner.h"
#include <chrono>

namespace hv {
namespace {

double msSince(std::chrono::steady_clock::time_point t0) {
  const auto now = std::chrono::steady_clock::now();
  return std::chrono::duration<double, std::milli>(now - t0).count();
}

}  // namespace

HierarchyResult extractHierarchy(const ScanConfig& cfg,
                                 const ExtractCallbacks& cb) {
  const auto t0 = std::chrono::steady_clock::now();
  ProgressEmitter em(cb, t0);
  HierarchyResult res;
  em.startScan();
  ScannedFiles scanned;
  std::string err;
  const ScanHooks hooks = em.scanHooks();
  if (!scanInputs(cfg, scanned, err, &hooks)) {
    res.fatalError = err;
    res.elapsedMs = msSince(t0);
    return res;
  }
  if (scanned.cancelled || em.cancelled()) {
    res.cancelled = true;
    res.elapsedMs = msSince(t0);
    return res;
  }
  em.scanned(scanned);
  res.rootDir = scanned.rootDir;
  res.sourceFiles = relativeList(scanned.sources, res.rootDir);
  res.headerFiles = relativeList(scanned.headers, res.rootDir);
  res.includeDirs = relativeList(scanned.includeDirs, res.rootDir);
  SlangInput in;
  in.sourceFiles = scanned.sources;
  in.includeDirs = scanned.includeDirs;
  in.defines = defineArgs(scanned.defines);
  in.topModule = cfg.topModule;
  in.rootDir = res.rootDir;
  in.collectConnections = cfg.collectConnections;
  const SlangOutput slangOut = runSlang(in, &em.callbacks());
  fillFromSlang(slangOut, res);
  if (slangOut.cancelled || em.cancelled()) {
    res.cancelled = true;
    res.elapsedMs = msSince(t0);
    return res;
  }
  if (res.ok) {
    em.emit(ProgressStage::Index, "미연결 파일·인덱스 정리 중");
    fillUsageAndUnconnected(res, scanned);
  }
  if (em.cancelled()) {
    res.cancelled = true;
    res.elapsedMs = msSince(t0);
    return res;
  }
  em.emitDone(res, scanned);
  res.elapsedMs = msSince(t0);
  return res;
}

}  // namespace hv
