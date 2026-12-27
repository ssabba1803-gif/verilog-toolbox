#include "parser/VerilogReader.h"
#include <QDir>
#include <QFileInfo>
#include "parser/SlangFrontend.h"
#include "parser/VerilogReaderInternal.h"
#include "pipeline/ExtractPipeline.h"

namespace bypass {
namespace {

QString fromStd(const std::string& s) { return QString::fromStdString(s); }

SourceError verilogErr(const QString& file, const QString& cause,
                       const QString& action) {
  SourceError e;
  e.file = file;
  e.cause = cause;
  e.action = action;
  e.target = toolbox::ErrorTarget::VerilogCode;
  return e;
}

SourceError envErr(const QString& file, const QString& cause,
                   const QString& action) {
  SourceError e = verilogErr(file, cause, action);
  e.target = toolbox::ErrorTarget::Environment;
  return e;
}

}  // namespace

bool parseVerilogFile(const QString& path, Design& out,
                      QVector<SourceError>& errors) {
  const QString fileName = QFileInfo(path).fileName();
  if (!QFileInfo::exists(path)) {
    errors.append(envErr(fileName, "파일을 찾을 수 없습니다(이동/삭제됨).",
        "파일 경로를 확인하고 다시 열어 주세요."));
    return false;
  }
  vpe::ExtractConfig cfg;
  cfg.inputFiles.push_back(path.toStdString());
  cfg.outputDir = QDir::tempPath().toStdString();
  const std::string tempBase =
      (QDir::tempPath() + "/verilog_toolbox_bypass").toStdString();
  vpe::SlangFrontend frontend;
  const vpe::ExtractResult res = vpe::analyzeInputs(cfg, frontend, tempBase);
  if (res.needsModuleChoice || res.modules.size() > 1) {
    SourceError e = verilogErr(fileName, "최상위 모듈 후보가 여러 개입니다.",
        "바이패스 모듈을 만들 모듈 하나만 남기거나 파일을 나눠 주세요.");
    e.target = toolbox::ErrorTarget::Settings;
    errors.append(e);
    return false;
  }
  if (res.status == "error" || res.modules.empty()) {
    SourceError e;
    e.file = fileName;
    e.cause = vdetail::resultErrorText(res, fileName);
    errors.append(e);
    return false;
  }
  const vpe::ModuleInfo& mod = res.modules.front();
  if (mod.ports.empty()) {
    errors.append(verilogErr(fileName, "모듈에 포트가 없습니다.",
        "포트가 선언된 모듈이어야 바이패스 모듈을 만들 수 있습니다."));
    return false;
  }
  Design design;
  design.sourceFile = path;
  design.moduleName = fromStd(mod.name);
  if (!vdetail::collectPorts(mod, fileName, design, errors)) {
    return false;
  }
  if (!vdetail::fillHeader(path, design, errors)) { return false; }
  out = design;
  return true;
}

}  // namespace bypass
