#include "FontSetup.h"
#include <QFont>
#include <QGuiApplication>

namespace toolbox_shell {

void applyToolboxFont(QGuiApplication& app) {
  QFont font;
  font.setFamilies({QStringLiteral("Arial Narrow"),
                    QStringLiteral("Pretendard"),
                    QStringLiteral("Malgun Gothic")});
  font.setStyleStrategy(QFont::PreferAntialias);
  app.setFont(font);
}

}  // namespace toolbox_shell
