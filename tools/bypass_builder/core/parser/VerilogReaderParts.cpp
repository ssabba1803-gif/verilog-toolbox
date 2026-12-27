#include "parser/VerilogReaderInternal.h"
#include <QRegularExpression>
#include "parser/WidthEval.h"
#include <QFile>
#include <QFileInfo>
#include "parser/VerilogHeader.h"
#include "pipeline/ExtractPipeline.h"
#include "types/ModuleInfo.h"

namespace bypass {
namespace vdetail {
namespace {

QString fromStd(const std::string& s) { return QString::fromStdString(s); }

}  // namespace

QMap<QString, qlonglong> parseParamDefaults(const QString& paramText) {
  QMap<QString, qlonglong> out;
  static const QRegularExpression re(QStringLiteral(
      "\\bparameter\\b[^=]*?\\b([A-Za-z_][A-Za-z0-9_$]*)\\s*=\\s*"
      "([^,)\\n]+)"));
  auto it = re.globalMatch(paramText);
  while (it.hasNext()) {
    const QRegularExpressionMatch m = it.next();
    const WidthValue v = evalWidthExpr(m.captured(2), out);
    if (v.syntaxOk && v.constant && v.value >= 0) {
      out.insert(m.captured(1), v.value);
    }
  }
  return out;
}

bool collectPorts(const vpe::ModuleInfo& mod, const QString& fileName,
                  Design& out, QVector<SourceError>& errors) {
  for (const vpe::PortInfo& p : mod.ports) {
    BypassPort port;
    port.direction = fromStd(p.direction).toLower();
    port.signal = fromStd(p.name);
    port.bitDepth = p.widthKnown ? QString::number(p.bitDepth)
                                 : fromStd(p.widthExpr);
    port.widthKnown = p.widthKnown;
    port.width = p.bitDepth;
    port.widthExpr = fromStd(p.widthExpr);
    if (port.direction == QLatin1String("inout")) {
      SourceError e;
      e.file = fileName;
      e.cause = QString("inout 포트 '%1'은(는) 바이패스 대상에서 지원하지 "
                        "않습니다.").arg(port.signal);
      e.action = "inout 포트를 input/output으로 나누거나 파일을 수정하세요.";
      e.target = toolbox::ErrorTarget::VerilogCode;
      errors.append(e);
      return false;
    }
    out.ports.append(port);
  }
  return true;
}

QString resultErrorText(const vpe::ExtractResult& res,
                        const QString& fileName) {
  for (const vpe::Diagnostic& d : res.diagnostics) {
    if (d.severity != vpe::Severity::Error) { continue; }
    const QString where = d.line > 0
        ? QString("%1:%2").arg(fileName).arg(d.line) : fileName;
    const QString fix = d.fixHint.empty()
        ? QStringLiteral(".v 파일의 해당 줄 문법을 확인하세요")
        : fromStd(d.fixHint);
    return toolbox::formatError(toolbox::ErrorTarget::VerilogCode, where,
                                fromStd(d.message), fix);
  }
  return toolbox::formatError(toolbox::ErrorTarget::VerilogCode, fileName,
      "Verilog 파일을 분석하지 못했습니다.", "문법 오류를 확인하세요.");
}

}  // namespace vdetail
}  // namespace bypass
