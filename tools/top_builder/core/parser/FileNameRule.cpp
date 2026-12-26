#include "parser/FileNameRule.h"
#include <QFileInfo>
#include <QRegularExpression>

namespace top {

bool parseModuleFileName(const QString& fileName, int& index,
                         QString& moduleName) {
  const QFileInfo info(fileName);
  if (info.suffix().compare(QLatin1String("xlsx"),
                            Qt::CaseInsensitive) != 0) {
    return false;
  }
  static const QRegularExpression re(QStringLiteral("^su(\\d+)_(.+)$"));
  const QRegularExpressionMatch m = re.match(info.completeBaseName());
  if (!m.hasMatch()) { return false; }
  bool ok = false;
  const int parsed = m.captured(1).toInt(&ok);
  if (!ok || parsed < 0) { return false; }
  const QString module = m.captured(2).trimmed();
  if (module.isEmpty()) { return false; }
  index = parsed;
  moduleName = module;
  return true;
}

QString instanceNameFor(int index, const QString& moduleName) {
  return QString("u_su%1_%2").arg(index).arg(moduleName);
}

}  // namespace top
