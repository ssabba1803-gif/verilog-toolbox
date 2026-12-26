#include "matcher/AutoMatchInternal.h"
#include <QSet>
#include "parser/TokenRules.h"

namespace top {
namespace matchdetail {

QString classifyGroup(const QVector<RowRef>& refs,
                      const QVector<ModuleSource>& modules, QString& type) {
  type.clear();
  QSet<int> instances;
  int inCount = 0;
  int outCount = 0;
  QString width;
  for (const RowRef& ref : refs) {
    const InputRow& row = modules.at(ref.mod).rows.at(ref.row);
    if (instances.contains(ref.mod)) {
      return QStringLiteral("같은 인스턴스에 같은 Signal Name이 중복됩니다");
    }
    instances.insert(ref.mod);
    if (width.isEmpty()) { width = row.bitDepth; }
    if (!sameBitDepth(width, row.bitDepth)) {
      return QStringLiteral("Bit Depth가 서로 달라 자동 연결할 수 없습니다");
    }
    if (row.direction == QLatin1String("output")) { ++outCount; }
    else { ++inCount; }
  }
  if (outCount > 1) {
    return QStringLiteral("드라이버(output)가 %1개(다중 드라이버)입니다")
        .arg(outCount);
  }
  if (outCount == 1 && inCount >= 1 && instances.size() < 2) {
    return QStringLiteral("한 인스턴스 안에 input과 output이 함께 있습니다");
  }
  if (outCount == 1 && inCount >= 1) {
    type = QStringLiteral("wire");
    return QString();
  }
  if (outCount == 1) {
    type = QStringLiteral("output");
    return QString();
  }
  if (inCount >= 1 && instances.size() == 1) {
    type = QStringLiteral("input");
    return QString();
  }
  if (inCount >= 1) {
    return QStringLiteral("output 없이 여러 인스턴스에 input만 있습니다");
  }
  return QStringLiteral("input/output 행이 없습니다");
}

}  // namespace matchdetail
}  // namespace top
