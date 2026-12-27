#include "api/MemBuilder.h"
#include <QFileInfo>
#include "exporter/TemplateWriter.h"
#include "generator/TclGen.h"
#include "generator/VerilogGen.h"
#include "parser/ConfigParse.h"
#include "parser/InitFile.h"
#include "parser/PortParse.h"
#include "parser/XlsxRead.h"

namespace mem {

bool buildFromDesign(const Design& design, MemResult& out) {
  out = MemResult();
  out.design = design;
  const QString file = QFileInfo(design.sourcePath).fileName();
  const QString shown = file.isEmpty() ? QStringLiteral("Memory Config")
                                       : file;
  parseConfig(design, shown, out.cfg, out.errors);
  if (!out.errors.isEmpty()) { return false; }
  const Config& cfg = out.cfg;
  out.moduleName = cfg.moduleName;
  out.outputName = cfg.moduleName + ".v";
  out.tclName = "create_" + cfg.moduleName + "_ip.tcl";
  out.hexName = cfg.moduleName + ".hex";
  out.coeName = cfg.moduleName + ".coe";
  QStringList words;
  const int initRow = design.settingRows.value("init file", 0);
  const bool initOk = loadInit(cfg, shown, initRow, words, out.errors);
  resolvePorts(design, cfg, shown, out.ports, out.errors);
  if (!initOk || !out.errors.isEmpty()) { return false; }
  if (cfg.memoryType == QLatin1String("ROM")) {
    out.hasInit = true;
    out.initCount = words.size();
    out.hexText = formatHex(words);
    out.coeText = formatCoe(words);
  }
  out.verilog = generateVerilog(cfg, out.ports);
  out.tcl = generateTcl(cfg, out.ports);
  out.ok = true;
  return true;
}

bool buildFromExcel(const QString& path, MemResult& out) {
  out = MemResult();
  Design design;
  QVector<SourceError> errors;
  if (!readXlsxDesign(path, design, errors)) {
    out.errors = errors;
    return false;
  }
  return buildFromDesign(design, out);
}

bool writeTemplate(const QString& path, QString& error) {
  return writeTemplateXlsx(path, error);
}

}  // namespace mem
