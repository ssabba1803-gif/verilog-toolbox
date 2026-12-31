#include "WinFrameNative.h"

#include <QByteArray>
#include <QList>
#include <QPointF>
#include <QRectF>
#include <QSizeF>
#include <QString>

#include <QQuickItem>

namespace {

// 숨김이거나 꺼진 아이템은 클릭을 받지 않는다(비활성 ResizeEdges 포함).
bool winFrameItemHidden(QQuickItem* item) {
    return !item->isVisible() || item->opacity() <= 0.0 || !item->isEnabled();
}

// QML에서 상호작용하는 컨트롤인지 클래스 이름으로 판별한다. MouseArea·버튼·
// 입력 필드·스크롤바 등이 해당하며, vtInteractive 속성으로 강제 지정도 된다.
bool winFrameClassInteractive(QQuickItem* item) {
    const QByteArray cls(item->metaObject()->className());
    if (cls.startsWith("QQuickMouseArea")) {
        return true;
    }
    if (cls.startsWith("QQuickAbstractButton")) {
        return true;
    }
    if (cls.startsWith("QQuickTextField")) {
        return true;
    }
    if (cls.startsWith("QQuickTextInput")) {
        return true;
    }
    if (cls.startsWith("QQuickComboBox")) {
        return true;
    }
    if (cls.startsWith("QQuickScrollBar")) {
        return true;
    }
    if (cls.startsWith("QQuickSpinBox")) {
        return true;
    }
    if (cls.startsWith("QQuickSlider")) {
        return true;
    }
    if (cls.startsWith("QQuickPopupItem")) {
        return true;
    }
    return item->property("vtInteractive").toBool();
}

bool winFrameItemContains(QQuickItem* item, const QPointF& scene) {
    const QPointF topLeft = item->mapToScene(QPointF(0.0, 0.0));
    const QRectF rect(topLeft, QSizeF(item->width(), item->height()));
    return rect.contains(scene);
}

bool winFrameHitItem(QQuickItem* item, const QPointF& scene) {
    if (!item || winFrameItemHidden(item)) {
        return false;
    }
    // 비Windows용 타이틀 바 드래그 MouseArea는 캡션 영역을 가리지 않는다.
    if (item->objectName() == QLatin1String("vtCaptionDrag")) {
        return false;
    }
    if (!winFrameItemContains(item, scene)) {
        return false;
    }
    if (winFrameClassInteractive(item)) {
        return true;
    }
    const QList<QQuickItem*> kids = item->childItems();
    for (QQuickItem* kid : kids) {
        if (winFrameHitItem(kid, scene)) {
            return true;
        }
    }
    return false;
}

}  // namespace

bool winFramePointInteractive(QQuickItem* root, const QPointF& scenePos) {
    return winFrameHitItem(root, scenePos);
}

bool winFramePointInCaption(QQuickItem* caption, const QPointF& scenePos) {
    if (!caption || !caption->isVisible()) {
        return false;
    }
    return winFrameItemContains(caption, scenePos);
}
