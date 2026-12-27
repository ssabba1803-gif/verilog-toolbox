#include "backend/StAppController.h"
#include <QClipboard>
#include <QGuiApplication>
#include <QMimeData>
#include "ErrorHint.h"
#ifdef ST_HAS_SVG
#include <QImage>
#include <QPainter>
#include <QSvgRenderer>
#endif

void StAppController::copySvg() {
  if (!hasTrace_ || svgText_.isEmpty()) {
    failSettings(QStringLiteral("PPT 도형 복사"),
        QStringLiteral("먼저 신호를 추적해 연결도를 만드세요."),
        QStringLiteral("신호명을 검색한 뒤 추적한 다음 복사하세요."));
    return;
  }
  auto* mime = new QMimeData();
  mime->setData(QStringLiteral("image/svg+xml"), svgText_.toUtf8());
  mime->setText(svgText_);
  QGuiApplication::clipboard()->setMimeData(mime);
  savedNote_ = QStringLiteral(
      "PPT 도형 복사: 벡터 SVG를 클립보드에 복사했습니다. PowerPoint에서 "
      "붙여넣기(Ctrl+V) 후 [도형으로 변환]을 누르면 개별 도형으로 편집됩니다.");
  pushUi();
}

void StAppController::copyPng() {
  if (!hasTrace_ || svgText_.isEmpty()) {
    failSettings(QStringLiteral("이미지 복사"),
        QStringLiteral("먼저 신호를 추적해 연결도를 만드세요."),
        QStringLiteral("신호명을 검색한 뒤 추적한 다음 복사하세요."));
    return;
  }
#ifdef ST_HAS_SVG
  QSvgRenderer renderer(svgText_.toUtf8());
  QImage img(1920, 1440, QImage::Format_ARGB32);
  img.fill(Qt::white);
  QPainter p(&img);
  p.setRenderHint(QPainter::Antialiasing, true);
  renderer.render(&p);
  p.end();
  QGuiApplication::clipboard()->setImage(img);
  savedNote_ =
      QStringLiteral("이미지 복사: 1920×1440 PNG를 클립보드에 복사했습니다.");
  pushUi();
#else
  failSettings(QStringLiteral("이미지 복사"),
      QStringLiteral("이 빌드에는 Qt SVG가 없어 PNG 변환을 할 수 없습니다."),
      QStringLiteral("[PPT 도형 복사] 또는 [PPTX 저장]을 사용하세요."));
#endif
}
