#include "parser/Hex16.h"
#include <QRegularExpression>

namespace apb_demux {

bool parseHex16(const QString& text, quint16& value, QString& cause) {
  const QString t = text.trimmed();
  if (t.isEmpty()) {
    cause = QStringLiteral("값이 비어 있습니다.");
    return false;
  }
  if (t.startsWith(QLatin1Char('-'))) {
    cause = QString("음수는 16비트 hex 범위(0x0000~0xFFFF)를 벗어납니다: '%1'")
                .arg(t);
    return false;
  }
  if (!t.startsWith(QLatin1String("0x")) &&
      !t.startsWith(QLatin1String("0X"))) {
    cause = QString("hex 형식(0x0000~0xFFFF)이 아닙니다: '%1'").arg(t);
    return false;
  }
  static const QRegularExpression digits(
      QStringLiteral("^[0-9A-Fa-f]+$"));
  const QString body = t.mid(2);
  if (!digits.match(body).hasMatch()) {
    cause = QString("hex 숫자가 아닌 문자가 있습니다: '%1'").arg(t);
    return false;
  }
  bool ok = false;
  const qulonglong raw = body.toULongLong(&ok, 16);
  if (!ok || raw > 0xFFFFULL) {
    cause = QString("0xFFFF를 초과합니다(16비트 범위 밖): '%1'").arg(t);
    return false;
  }
  value = static_cast<quint16>(raw);
  return true;
}

}  // namespace apb_demux
