#pragma once

#include <QAbstractNativeEventFilter>
#include <QByteArray>
#include <QObject>
#include <QPointF>
#include <QtGlobal>

class QQuickItem;
class QQuickWindow;

// Windows 프레임리스 QQuickWindow용 네이티브 프레임 도우미.
// WS_THICKFRAME 계열 스타일을 켜 Win+방향키 스냅을 살리고, WM_NCCALCSIZE로
// 비클라이언트 영역을 지워 테두리 없이 그리게 하며, 최대화는 작업 영역에
// 0px 여백으로 고정한다. WM_NCHITTEST는 DPI 반영 8방향 리사이즈 경계와
// 상단 타이틀 바(vtCaptionBar) 드래그를 HTCAPTION으로 돌려주고 QML 버튼은
// HTCLIENT로 남긴다. 비Windows에서는 아무 일도 하지 않는다.
class WinFrameNative : public QObject, public QAbstractNativeEventFilter {
    Q_OBJECT
public:
    explicit WinFrameNative(QObject* parent = nullptr);
    ~WinFrameNative() override;
    void attach(QQuickWindow* window);
    bool nativeEventFilter(const QByteArray& eventType, void* message,
                           qintptr* result) override;

signals:
    void maximizedChanged(bool maximized);

private:
    bool handleNcCalcSize(void* message, qintptr* result);
    bool handleGetMinMaxInfo(void* message, qintptr* result);
    bool handleNcHitTest(void* message, qintptr* result);
    void handleSize(void* message);
    void handleWindowPosChanging(void* message);
    void ensureNativeFrame();
    QQuickItem* captionItem() const;

    QQuickWindow* m_window = nullptr;
    quintptr m_hwnd = 0;
    mutable QQuickItem* m_caption = nullptr;
    bool m_maximized = false;
    bool m_adjusting = false;
    bool m_filterInstalled = false;
};

// QML 아이템 트리에서 장면 좌표(scenePos)가 상호작용 컨트롤 위인지.
bool winFramePointInteractive(QQuickItem* root, const QPointF& scenePos);

// 캡션 바 아이템(vtCaptionBar) 영역 안인지(장면 좌표).
bool winFramePointInCaption(QQuickItem* caption, const QPointF& scenePos);
