#pragma once
#include <QString>
#include <QStringList>

namespace mem {
namespace initdetail {

bool isHexDigits(const QString& t);
QStringList hexTokens(const QString& body, bool& ok, int maxWords = -1,
                      bool* tooMany = nullptr);
QString stripLineComments(const QString& text);
// memory_initialization_radix=16 인지 확인한다.
bool readRadix(const QString& text, QString& cause, QString& action);

}  // namespace initdetail
}  // namespace mem
