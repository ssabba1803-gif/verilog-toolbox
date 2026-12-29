#include "sim/SimRunInternal.h"
#include <QFile>
#include <QRegularExpression>

namespace apb {
namespace sim {

bool writeSimText(const QString& path, const QString& text) {
  QFile file(path);
  if (!file.open(QIODevice::WriteOnly | QIODevice::Truncate)) { return false; }
  const QByteArray data = text.toUtf8();
  return file.write(data) == data.size();
}

void fillSimCounts(SimRunResult& res) {
  static const QRegularExpression re(
      QStringLiteral("APB_SIM_RESULT checks=(\\d+) errors=(\\d+)"));
  const QRegularExpressionMatch m = re.match(res.log);
  if (!m.hasMatch()) { return; }
  res.checks = m.captured(1).toInt();
  res.errors = m.captured(2).toInt();
}

}  // namespace sim
}  // namespace apb
