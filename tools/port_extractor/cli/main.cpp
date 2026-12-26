#include <cstdio>
#include <cstdlib>
#include <string>
#include <vector>
#include <QCoreApplication>
#ifdef _WIN32
#include <windows.h>
#endif
#include "CliOptions.h"
#include "../core/file_guard/TempPaths.h"
#include "../core/file_guard/TimeStamp.h"
#include "../core/parser/SlangFrontend.h"
#include "../core/pipeline/ExtractPipeline.h"

namespace {
void printDiagnostics(const vpe::ExtractResult& res) {
  for (const vpe::Diagnostic& d : res.diagnostics) {
    std::fprintf(d.severity == vpe::Severity::Error ? stderr : stdout,
        "[%s] %s:%d:%d %s%s%s\n", vpe::severityText(d.severity),
        d.file.c_str(), d.line, d.column, d.message.c_str(),
        d.fixHint.empty() ? "" : " / 해결: ", d.fixHint.c_str());
  }
}

void printSummary(const vpe::ExtractResult& res) {
  int ports = 0;
  for (const vpe::ModuleInfo& m : res.modules) {
    ports += static_cast<int>(m.ports.size());
  }
  std::printf("모듈 %zu개, 포트 %d개, 상태 %s\n", res.modules.size(),
              ports, res.status.c_str());
  std::printf("Excel: %s\n보고서: %s\n", res.outputs.xlsx.c_str(),
              res.outputs.report.c_str());
}

// Qt·정적 라이브러리의 종료 소멸자에서 Windows 접근 위반(0xC0000005)이
// 발생한다. 저장·출력을 모두 끝낸 뒤이므로 버퍼만 비우고 즉시 종료한다.
[[noreturn]] void finish(int code) {
  std::fflush(nullptr);
  std::_Exit(code);
}
}  // namespace

int main(int argc, char** argv) {
  // 파이프로 실행해도 출력이 바로 보이도록 버퍼링을 끈다.
  std::setvbuf(stdout, nullptr, _IONBF, 0);
  std::setvbuf(stderr, nullptr, _IONBF, 0);
  QCoreApplication app(argc, argv);
  QCoreApplication::setOrganizationName("SolSol");
  QCoreApplication::setApplicationName("VerilogPortExtractor");
#ifdef _WIN32
  // 콘솔과 인자 모두 UTF-8로 다룬다(한글 경로·메시지).
  SetConsoleOutputCP(CP_UTF8);
#endif
  std::vector<std::string> args;
  for (const QString& a : QCoreApplication::arguments()) {
    args.push_back(a.toStdString());
  }
  CliOptionsResult opt = parseCli(args);
  if (opt.help) { printCliUsage(); finish(0); }
  if (!opt.ok) {
    std::fprintf(stderr, "%s\n", opt.error.c_str());
    finish(2);
  }
  vpe::SlangFrontend fe;
  vpe::ExtractResult res = vpe::analyzeInputs(opt.config, fe,
                                              vpe::tempBaseDir());
  printDiagnostics(res);
  if (res.status == "error") { finish(2); }
  std::string err;
  if (!vpe::saveExtractOutputs(opt.config, res, vpe::nowStamp(), err)) {
    std::fprintf(stderr, "저장 실패: %s\n", err.c_str());
    finish(2);
  }
  printSummary(res);
  finish(res.status == "warning" ? 1 : 0);
}
