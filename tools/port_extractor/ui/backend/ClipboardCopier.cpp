#include "ClipboardCopier.h"
#include <QClipboard>
#include <QGuiApplication>
#include <QMimeData>

void ClipboardCopier::copyRichText(const QString& text, const QString& html) {
  QClipboard* board = QGuiApplication::clipboard();
  if (board == nullptr) { return; }
  QMimeData* mime = new QMimeData();
  mime->setText(text);
  mime->setHtml(html);
  board->setMimeData(mime);
}

void ClipboardCopier::copySvg(const QString& svg) {
  QClipboard* board = QGuiApplication::clipboard();
  if (board == nullptr) { return; }
  QMimeData* mime = new QMimeData();
  mime->setData(QStringLiteral("image/svg+xml"), svg.toUtf8());
  mime->setText(svg);
  board->setMimeData(mime);
}
