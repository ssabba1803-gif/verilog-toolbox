#include "WinFrameNative.h"

#include <QPointF>
#include <QtGlobal>

#include "WinFrameGeom.h"

#ifdef Q_OS_WIN
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#include <windowsx.h>

#include <QQuickItem>
#include <QQuickWindow>
#endif

#ifdef Q_OS_WIN

namespace {

// GetDpiForWindow을 동적으로 찾는다(어떤 SDK/WINVER에서도 동작) 못 찾으면 96.
UINT winFrameDpiForWindow(HWND hwnd) {
    using Fn = UINT(WINAPI*)(HWND);
    HMODULE user32 = GetModuleHandleW(L"user32.dll");
    if (!user32) {
        return 96;
    }
    auto fn = reinterpret_cast<Fn>(GetProcAddress(user32, "GetDpiForWindow"));
    if (!fn) {
        return 96;
    }
    const UINT dpi = fn(hwnd);
    return dpi > 0 ? dpi : 96;
}

LRESULT winFrameToLResult(vtframe::Hit hit) {
    switch (hit) {
        case vtframe::Hit::Caption: return HTCAPTION;
        case vtframe::Hit::Left: return HTLEFT;
        case vtframe::Hit::Right: return HTRIGHT;
        case vtframe::Hit::Top: return HTTOP;
        case vtframe::Hit::Bottom: return HTBOTTOM;
        case vtframe::Hit::TopLeft: return HTTOPLEFT;
        case vtframe::Hit::TopRight: return HTTOPRIGHT;
        case vtframe::Hit::BottomLeft: return HTBOTTOMLEFT;
        case vtframe::Hit::BottomRight: return HTBOTTOMRIGHT;
        default: return HTCLIENT;
    }
}

}  // namespace

// WM_NCHITTEST: 좌표를 ScreenToClient로 클라이언트 기준(px)으로 바꿔 Qt의
// 논리 좌표(장면 DIP)로 환산한다. 상호작용 컨트롤(창 버튼·도구 헤더 버튼)이
// 최우선으로 HTCLIENT, 그다음 DPI 반영 8방향 리사이즈 경계, 마지막으로
// 상단 타이틀 바(vtCaptionBar) 캡션 드래그 띠 순서다.
bool WinFrameNative::handleNcHitTest(void* message, qintptr* result) {
    auto* msg = static_cast<MSG*>(message);
    if (IsIconic(msg->hwnd)) {
        return false;
    }
    POINT pt{ GET_X_LPARAM(msg->lParam), GET_Y_LPARAM(msg->lParam) };
    RECT cr{};
    if (!ScreenToClient(msg->hwnd, &pt) || !GetClientRect(msg->hwnd, &cr)) {
        return false;
    }
    const int px = int(pt.x);
    const int py = int(pt.y);
    const int w = int(cr.right - cr.left);
    const int h = int(cr.bottom - cr.top);
    if (px < 0 || py < 0 || px >= w || py >= h) {
        return false;
    }
    const bool zoomed = IsZoomed(msg->hwnd) != FALSE;
    const int dpi = int(winFrameDpiForWindow(msg->hwnd));
    const int border = vtframe::resizeBorder(dpi);
    qreal dpr = m_window ? m_window->devicePixelRatio() : 1.0;
    if (dpr <= 0.0) {
        dpr = 1.0;
    }
    const QPointF scene(px / dpr, py / dpr);
    QQuickItem* root = m_window ? m_window->contentItem() : nullptr;
    const bool interactive = winFramePointInteractive(root, scene);
    const bool caption = !interactive
        && winFramePointInCaption(captionItem(), scene);
    *result = winFrameToLResult(vtframe::resolveFrameHit(
        interactive, caption, px, py, w, h, border, zoomed));
    return true;
}

#else

bool WinFrameNative::handleNcHitTest(void*, qintptr*) { return false; }

#endif
