#include "WinFrameNative.h"

#include <QCoreApplication>
#include <QQuickItem>
#include <QQuickWindow>
#include <QString>

#ifdef Q_OS_WIN
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#endif

#include "WinFrameWinUtil.h"

#ifdef Q_OS_WIN
namespace {

bool winFrameIsMsg(const QByteArray& type) {
    return type == "windows_generic_MSG" || type == "windows_dispatcher_MSG";
}

}  // namespace
#endif

WinFrameNative::WinFrameNative(QObject* parent) : QObject(parent) {}

WinFrameNative::~WinFrameNative() {
#ifdef Q_OS_WIN
    if (m_filterInstalled && QCoreApplication::instance()) {
        QCoreApplication::instance()->removeNativeEventFilter(this);
    }
#endif
}

void WinFrameNative::attach(QQuickWindow* window) {
    if (!window || m_window) {
        return;
    }
    m_window = window;
    m_hwnd = quintptr(window->winId());
#ifdef Q_OS_WIN
    vtframe_native::applyFrame(m_hwnd);
    if (QCoreApplication::instance()) {
        QCoreApplication::instance()->installNativeEventFilter(this);
        m_filterInstalled = true;
    }
#endif
}

// 창이 다시 보일 때 Qt가 스타일을 되돌렸으면 프레임 스타일을 재적용한다.
void WinFrameNative::ensureNativeFrame() {
    if (m_hwnd != 0) {
        vtframe_native::applyFrame(m_hwnd);
    }
}

QQuickItem* WinFrameNative::captionItem() const {
    if (m_caption || !m_window) {
        return m_caption;
    }
    QQuickItem* root = m_window->contentItem();
    if (!root) {
        return nullptr;
    }
    m_caption = root->findChild<QQuickItem*>(QStringLiteral("vtCaptionBar"));
    return m_caption;
}

QQuickItem* WinFrameNative::controlsItem() const {
    if (m_controls || !m_window) {
        return m_controls;
    }
    QQuickItem* root = m_window->contentItem();
    if (!root) {
        return nullptr;
    }
    m_controls =
        root->findChild<QQuickItem*>(QStringLiteral("vtWindowControls"));
    return m_controls;
}

bool WinFrameNative::nativeEventFilter(const QByteArray& eventType,
                                       void* message, qintptr* result) {
    Q_UNUSED(eventType);
    Q_UNUSED(message);
    Q_UNUSED(result);
#ifdef Q_OS_WIN
    if (!winFrameIsMsg(eventType) || !m_window || m_hwnd == 0) {
        return false;
    }
    auto* msg = static_cast<MSG*>(message);
    if (!msg || quintptr(msg->hwnd) != m_hwnd) {
        return false;
    }
    switch (msg->message) {
        case WM_NCCALCSIZE:
            return handleNcCalcSize(message, result);
        case WM_GETMINMAXINFO:
            return handleGetMinMaxInfo(message, result);
        case WM_NCHITTEST:
            return handleNcHitTest(message, result);
        case WM_WINDOWPOSCHANGING:
            handleWindowPosChanging(message);
            break;
        case WM_SIZE:
            handleSize(message);
            break;
        case WM_SHOWWINDOW:
            ensureNativeFrame();
            break;
        default:
            break;
    }
#endif
    return false;
}
