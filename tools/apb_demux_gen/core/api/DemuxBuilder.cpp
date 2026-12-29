#include "api/DemuxBuilder.h"
#include "exporter/TemplateWriter.h"
#include "generator/DemuxGenerator.h"
#include "parser/XlsxRead.h"
#include "validator/RowValidator.h"

namespace apb_demux {

bool buildFromRaw(const QVector<RawRow>& raw, DemuxResult& out) {
  out = DemuxResult();
  const bool ok = validateRows(raw, out);
  generateArtifacts(out);
  return ok;
}

bool buildFromExcel(const QString& path, DemuxResult& out) {
  out = DemuxResult();
  out.fromExcel = true;
  out.sourcePath = path;
  RawSheet sheet;
  if (!readExcelRows(path, sheet)) {
    out.issues.clear();
    out.issues.append(sheet.fileIssue);
    out.ok = false;
    return false;
  }
  const bool ok = validateRows(sheet.rows, out);
  generateArtifacts(out);
  return ok;
}

bool writeTemplate(const QString& path, QString& error) {
  return writeTemplateXlsx(path, error);
}

QVector<RawRow> templateSampleRows() {
  struct Def {
    const char* sub;
    const char* alg;
    const char* base;
    const char* end;
    const char* desc;
  };
  static const Def kRows[] = {
      {"A1A", "AAA", "0x0000", "0x03FF", "App Core control"},
      {"A1A", "BBB", "0x0400", "0x07FF", "DMA channel"},
      {"A1A", "CCC", "0x0800", "0x0BFF", "Timer / PWM"},
      {"A1B", "DDD", "0x1000", "0x13FF", "Display pipe"},
      {"A1B", "EEE", "0x1400", "0x17FF", "ISP block"},
      {"A1C", "FFF", "0x1800", "0x1BFF", "Camera control"},
      {"A1C", "GGG", "0x1C00", "0x1FFF", "Sensor bridge"},
      {"A1D", "HHH", "0x2000", "0x23FF", "Audio DSP"},
      {"A2A", "III", "0x3000", "0x33FF", "NPU core"},
      {"A2A", "JJJ", "0x3400", "0x37FF", "NPU shard"},
      {"A2B1", "KKK", "0x4000", "0x43FF", "Modem link"},
      {"A2B2", "LLL", "0x5000", "0x53FF", "Security engine"},
  };
  QVector<RawRow> rows;
  int excelRow = 2;
  for (const Def& d : kRows) {
    RawRow r;
    r.excelRow = excelRow++;
    r.subTop = QString::fromLatin1(d.sub);
    r.algorithm = QString::fromLatin1(d.alg);
    r.baseText = QString::fromLatin1(d.base);
    r.endText = QString::fromLatin1(d.end);
    r.description = QString::fromLatin1(d.desc);
    rows.append(r);
  }
  return rows;
}

}  // namespace apb_demux
