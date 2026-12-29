#include "verify/Verify.h"
#include <QRegularExpression>

namespace top::verify {

VerifyResult verifyExternalTop(const QString& topName,
                               const BuildResult& excel,
                               const QString& topCode) {
  return verifyTopCode(topName, excel.modules, excel.nets, excel.params,
                       topCode, {});
}

QString detectTopModuleName(const QString& topCode) {
  static const QRegularExpression re(
      "\\bmodule\\s+([A-Za-z_$][A-Za-z0-9_$]*)\\s*[#(;]");
  const QStringList lines = topCode.split(QLatin1Char('\n'));
  for (QString line : lines) {
    const int comment = line.indexOf("//");
    if (comment >= 0) { line = line.left(comment); }
    const auto match = re.match(line);
    if (match.hasMatch()) { return match.captured(1); }
  }
  return QString();
}

}  // namespace top::verify
