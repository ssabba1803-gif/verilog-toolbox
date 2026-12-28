#include "backend/VpeFolderController.h"
#include <QFile>
#include <QUrl>
#include <QVariantMap>
#include "ClipboardCopier.h"

void VpeFolderController::selectEntry(int index) {
  if (busy_ || index < 0 || index >= items_.size()) { return; }
  if (pv_.selectedIndex == index && !pv_.preview.isEmpty()) { return; }
  pv_.selectedIndex = index;
  pv_.preview = buildPreview(items_[index]);
  pushUi();
}

void VpeFolderController::refreshPreviewSelection() {
  pv_.reset();
  for (int i = 0; i < items_.size(); ++i) {
    if (!items_[i].recognized || items_[i].topRole == "top") { continue; }
    pv_.selectedIndex = i;
    pv_.preview = buildPreview(items_[i]);
    break;
  }
  if (pv_.selectedIndex >= 0) { return; }
  pv_.selectedIndex = -1;
  pv_.preview.clear();
}

void VpeFolderController::copyBlockSvg() {
  const QString url = pv_.preview.value("blockUrl").toString();
  if (url.isEmpty()) { return; }
  QFile f(QUrl(url).toLocalFile());
  if (!f.open(QIODevice::ReadOnly)) { return; }
  const QString svg = QString::fromUtf8(f.readAll());
  f.close();
  if (svg.isEmpty()) { return; }
  ClipboardCopier::copySvg(svg);
  pv_.preview.insert("note", QStringLiteral(
      "PPT 도형 복사 완료 — PowerPoint에서 Ctrl+V 후 [도형으로 변환]"));
  pushUi();
}
