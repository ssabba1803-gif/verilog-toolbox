#include "parser/VerilogKeywords.h"
#include <QByteArray>
#include <QRegularExpression>
#include <cstddef>
#include <string_view>
#include "ReservedKeywords.h"

namespace top {

bool isVerilogKeyword(const QString& word) {
  const QByteArray utf8 = word.toUtf8();
  return toolbox::isVerilogKeyword(
      std::string_view(utf8.constData(), static_cast<size_t>(utf8.size())));
}

bool isVerilogIdentifier(const QString& word) {
  static const QRegularExpression re(
      QStringLiteral("^[A-Za-z_][A-Za-z0-9_$]*$"));
  if (!re.match(word).hasMatch()) { return false; }
  return !isVerilogKeyword(word);
}

}  // namespace top
