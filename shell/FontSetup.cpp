#include "FontSetup.h"
#include <QFont>
#include <QFontDatabase>
#include <QGuiApplication>
#include <QStringList>

namespace toolbox_shell {

void applyToolboxFont(QGuiApplication& app) {
  const QStringList wanted = {
      QStringLiteral("Pretendard"), QStringLiteral("Noto Sans KR"),
      QStringLiteral("Noto Sans CJK KR"), QStringLiteral("Malgun Gothic"),
      QStringLiteral("Segoe UI")};
  const QStringList have = QFontDatabase::families();
  for (const QString& family : wanted) {
    if (!have.contains(family)) { continue; }
    QFont font(family);
    font.setStyleStrategy(QFont::PreferAntialias);
    app.setFont(font);
    return;
  }
}

}  // namespace toolbox_shell
