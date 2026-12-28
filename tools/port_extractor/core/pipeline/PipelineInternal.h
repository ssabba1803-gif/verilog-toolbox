#pragma once
#include <map>
#include <string>
#include <vector>
#include "../file_guard/BackupPlanner.h"
#include "../parser/Frontend.h"
#include "../reader/InputPreparer.h"
#include "../types/ExtractResult.h"

namespace vpe {
namespace pipeline {
std::string mapToOriginal(const PreparedInputs& prep,
                          const std::string& tempFile);
const std::string* findSourceText(const PreparedInputs& prep,
                                  const std::string& origPath);
std::map<std::string, long long> defineInts(
    const std::map<std::string, std::string>& defines);
std::map<std::string, long long> mergedDefineInts(
    const std::map<std::string, std::string>& cfgDefines,
    const std::map<std::string, std::string>& autoDefines);
std::vector<std::string> collectUsedDefines(
    const std::map<std::string, std::string>& defines,
    const PreparedInputs& prep);
void addError(ExtractResult& res, const std::string& stage,
              const std::string& file, const std::string& msg,
              const std::string& hint = "",
              const std::string& code = "");
bool hasErrors(const ExtractResult& res);
void finishStatus(ExtractResult& res);
void filterSubmoduleDiagnostics(const PreparedInputs& prep,
                                const std::vector<std::string>& keepModules,
                                ExtractResult& res);
void softenParseErrors(const PreparedInputs& prep, const FrontendResult& fr,
                       ExtractResult& res);
void enrichDiagnostics(const PreparedInputs& prep, ExtractResult& res);
std::vector<std::string> keepModuleNames(const ExtractConfig& cfg,
                                         const FrontendResult& fr);
void extractSelectedPorts(const ExtractConfig& cfg, const PreparedInputs& prep,
                 FrontendResult& fr, ExtractResult& res);
void applyTopIntegration(const ExtractConfig& cfg, const PreparedInputs& prep,
                         ExtractResult& res, const std::string& tempRoot);
void validateAndDiff(const ExtractConfig& cfg,
                     const PreparedInputs& prep, ExtractResult& res);
std::string outDirOf(const ExtractConfig& cfg, const std::string& input);
bool writePair(const std::string& xlsxTemp, const std::string& txtTemp,
               const ExtractConfig& cfg, const ExtractResult& res,
               std::string& error);
}  // namespace pipeline
}  // namespace vpe
