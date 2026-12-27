#include <filesystem>
#include <set>
#include <string>
#include <vector>
#include "FolderBatchInternal.h"
#include "../exporter/ExcelBook.h"
#include "../exporter/ExcelWriter.h"
#include "../exporter/ReportBuilder.h"
#include "../exporter/SheetNames.h"
#include "../file_guard/BackupPlanner.h"
#include "../file_guard/FileGuard.h"
#include "../file_guard/FileLockChecker.h"
#include "../file_guard/PathUtil.h"
#include "PipelineCommit.h"
#include "PipelineInternal.h"

namespace vpe {
namespace batch {
namespace {
std::string xlsxKey(const std::string& dir, const std::string& base) {
  const std::string path = pathToUtf8(pathFromUtf8(dir) / (base + ".xlsx"));
  return pathKey(path);
}
}  // namespace

std::string uniqueBaseName(const std::string& dir, const std::string& base,
                           std::set<std::string>& used) {
  std::string cand = base;
  int n = 2;
  while (used.count(xlsxKey(dir, cand)) != 0) {
    cand = base + "_" + std::to_string(n);
    ++n;
  }
  used.insert(xlsxKey(dir, cand));
  return cand;
}

bool saveSingleXlsx(const ExtractConfig& cfg, ExtractResult& res,
                    const std::string& base, const std::string& stamp,
                    std::string& outPath, std::string& error) {
  const std::string dir = pipeline::outDirOf(cfg, res.inputFile);
  const std::filesystem::path outDir = pathFromUtf8(dir);
  const std::string finalPath = pathToUtf8(outDir / (base + ".xlsx"));
  OutputPlan xp = planOutput(dir, base, ".xlsx", fileExists(finalPath),
                             isFileLocked(finalPath), stamp);
  std::vector<ReportRow> rows = buildReportRows(res, cfg, res.generatedAt);
  ExcelBook book;
  book.modules = res.modules;
  book.changes = res.changes;
  book.reportRows = rows;
  if (!writeExcelWorkbook(xp.tempPath, book, error)) {
    removeFile(xp.tempPath);
    return false;
  }
  pipeline::CommitOutcome out = pipeline::commitOutput(xp);
  if (!out.ok) {
    error = out.error + " / " + out.state;
    return false;
  }
  res.outputs.xlsx = xp.finalPath;
  res.outputs.xlsxBackup = xp.backupPath;
  res.saved = true;
  outPath = xp.finalPath;
  return true;
}
}  // namespace batch
}  // namespace vpe
