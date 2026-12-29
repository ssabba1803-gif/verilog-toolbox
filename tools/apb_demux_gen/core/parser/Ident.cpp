#include "parser/Ident.h"
#include <QByteArray>
#include <QRegularExpression>
#include <string_view>
#include "ReservedKeywords.h"

namespace apb_demux {

bool isSimpleIdentifier(const QString& word) {
  static const QRegularExpression re(
      QStringLiteral("^[A-Za-z_][A-Za-z0-9_]*$"));
  return re.match(word).hasMatch();
}

bool isReservedWord(const QString& word) {
  const QByteArray utf8 = word.toUtf8();
  return toolbox::isApbReservedKeyword(
      std::string_view(utf8.constData(), static_cast<size_t>(utf8.size())));
}

}  // namespace apb_demux
