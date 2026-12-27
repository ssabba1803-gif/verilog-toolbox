#include "parser/TbVpeParser.h"
#include <QDir>
#include <QFileInfo>
#include <cstdio>
#include "ErrorHint.h"
#include "parser/SlangFrontend.h"
#include "pipeline/ExtractPipeline.h"
namespace tb {
namespace {
QString fromStd(const std::string& s) { return QString::fromStdString(s); }
QString firstErrorText(const vpe::ExtractResult& res,
                       const QString& fileName) {
  for (const vpe::Diagnostic& d : res.diagnostics) {
    if (d.severity != vpe::Severity::Error) { continue; }
    const int line = d.line > 0 ? d.line : 0;
    const QString where = line > 0 ? QString("%1:%2").arg(fileName).arg(line)
                                   : fileName;
    const QString fix = d.fixHint.empty()
        ? QStringLiteral(".v 파일의 해당 줄 문법을 확인하세요")
        : fromStd(d.fixHint);
    return toolbox::formatError(toolbox::ErrorTarget::VerilogCode, where,
                                fromStd(d.message), fix);
  }
  return toolbox::formatError(
      toolbox::ErrorTarget::VerilogCode, fileName,
      "Verilog 파일을 분석하지 못했습니다.",
      "문법 오류·SystemVerilog 전용 문법이 없는지 확인하세요.");
}
}  // namespace
bool parseVerilogFile(const QString& path, TbDesign& out, QString& error) {
  const QString fileName = QFileInfo(path).fileName();
  if (!QFileInfo::exists(path)) {
    error = toolbox::formatError(
        toolbox::ErrorTarget::Environment, fileName,
        "파일을 찾을 수 없습니다(이동/삭제됨).",
        "파일 경로를 확인하고 다시 열어 주세요.");
    return false;
  }
  fprintf(stderr, "TBDBG VPE1\n");
  bool ok = false;
  {
    vpe::ExtractConfig cfg;
    cfg.inputFiles.push_back(path.toStdString());
    cfg.outputDir = QDir::tempPath().toStdString();
    const std::string tempBase =
        (QDir::tempPath() + "/verilog_toolbox_tb").toStdString();
    vpe::SlangFrontend frontend;
    const vpe::ExtractResult res = vpe::analyzeInputs(cfg, frontend, tempBase);
    fprintf(stderr, "TBDBG VPE3 %s %zu\n", res.status.c_str(),
            res.modules.size());
    if (res.needsModuleChoice || res.modules.size() > 1) {
      error = toolbox::formatError(toolbox::ErrorTarget::Settings, fileName,
          "최상위 모듈 후보가 여러 개입니다.",
          "테스트벤치를 만들 모듈 하나만 남기거나 파일을 나눠 주세요.");
      return false;
    }
    if (res.status == "error" || res.modules.empty()) {
      error = firstErrorText(res, fileName);
      return false;
    }
    const vpe::ModuleInfo& mod = res.modules.front();
    if (mod.ports.empty()) {
      error = toolbox::formatError(toolbox::ErrorTarget::VerilogCode,
          fileName, "모듈에 포트가 없습니다.",
          "테스트벤치를 만들려면 port 선언이 있는 모듈이어야 합니다.");
      return false;
    }
    out = TbDesign(); out.moduleName = fromStd(mod.name);
    out.sourceFile = path;
    fprintf(stderr, "TBDBG VPE4 ports=%zu\n", mod.ports.size());
    for (const vpe::PortInfo& p : mod.ports) {
      TbPort port;
      port.name = fromStd(p.name);
      port.direction = fromStd(p.direction).toLower();
      port.width = p.bitDepth; port.widthKnown = p.widthKnown;
      port.widthExpr = fromStd(p.widthExpr);
      if (!port.widthKnown) { out.addParametersFrom(port.widthExpr); }
      out.ports.append(port);
    }
    fprintf(stderr, "TBDBG VPE5\n"); ok = true;
  }
  fprintf(stderr, "TBDBG VPE6\n");
  return ok;
}
}  // namespace tb
