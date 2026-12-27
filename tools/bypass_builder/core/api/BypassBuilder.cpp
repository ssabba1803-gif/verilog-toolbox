#include "api/BypassBuilder.h"
#include "exporter/TemplateWriter.h"
#include "generator/VerilogGenerator.h"
#include "parser/VerilogReader.h"
#include "parser/XlsxReader.h"
#include "validator/RuleResolver.h"

namespace bypass {
namespace {

void countRules(BypassResult& out) {
  for (const Rule& r : out.rules) {
    if (r.kind == Rule::Direct) { ++out.directCount; }
    if (r.kind == Rule::PreadyOne) { ++out.preadyCount; }
    if (r.kind == Rule::Zero) { ++out.zeroCount; }
    if (r.kind == Rule::Constant) { ++out.constCount; }
  }
}

void countPorts(BypassResult& out) {
  for (const BypassPort& p : out.design.ports) {
    if (p.direction == QLatin1String("input")) { ++out.inputCount; }
    if (p.direction == QLatin1String("output")) { ++out.outputCount; }
  }
}

}  // namespace

bool buildFromDesign(const Design& design, BypassResult& out) {
  out = BypassResult();
  out.design = design;
  out.moduleName = design.moduleName;
  out.outputName = design.moduleName + "_bypass";
  countPorts(out);
  if (!resolveRules(out.design, out.rules, out.errors)) { return false; }
  countRules(out);
  out.code = generateBypassCode(out.design, out.rules);
  out.ok = true;
  return true;
}

bool buildFromExcel(const QString& path, BypassResult& out) {
  out = BypassResult();
  Design design;
  QVector<SourceError> errors;
  if (!parseXlsxFile(path, design, errors)) {
    out.errors = errors;
    return false;
  }
  return buildFromDesign(design, out);
}

bool buildFromVerilog(const QString& path, BypassResult& out) {
  out = BypassResult();
  Design design;
  QVector<SourceError> errors;
  if (!parseVerilogFile(path, design, errors)) {
    out.errors = errors;
    return false;
  }
  return buildFromDesign(design, out);
}

bool writeTemplate(const QString& path, const Design* design,
                   QString& error) {
  return writeTemplateXlsx(path, design, error);
}

}  // namespace bypass
