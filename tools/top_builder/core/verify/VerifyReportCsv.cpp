#include "verify/VerifyReport.h"
#include <QStringList>

namespace top::verify {
namespace csvdetail {

QString quote(const QString& field) {
  QString out = field;
  out.replace("\"", "\"\"");
  return "\"" + out + "\"";
}

QString joinRow(const QStringList& fields) {
  QStringList out;
  for (const QString& f : fields) { out << quote(f); }
  return out.join(",");
}

}  // namespace csvdetail

QString verifyReportCsv(const VerifyResult& r) {
  QStringList out;
  out << "status,instance,module,port,dir,port_bits,expected,actual,"
         "message,excel_file,excel_row,top_line,bits";
  for (const VerifyRow& row : r.rows) {
    QStringList f;
    f << statusKey(row.status) << row.instance << row.moduleName
      << row.port << row.dir << row.portBits << row.expected << row.actual
      << row.message << row.file << QString::number(row.excelRow)
      << QString::number(row.topLine) << QString::number(row.bitCount);
    out << csvdetail::joinRow(f);
  }
  return out.join("\n") + "\n";
}

}  // namespace top::verify
