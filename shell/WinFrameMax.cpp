#include "WinFrameNative.h"

#include <QtGlobal>

#include "WinFrameGeom.h"
#include "WinFrameWinUtil.h"

#ifdef Q_OS_WIN
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <dwmapi.h>
#include <windows.h>
#ifdef _MSC_VER
#pragma comment(lib, "dwmapi.lib")
#endif
#endif

#ifdef Q_OS_WIN

namespace vtframe_native {
namespace {

constexpr DWORD kWinFrameCornerPref = 33;  // DWMWA_WINDOW_CORNER_PREFERENCE
constexpr DWORD kWinFrameCornerDefault = 0;  // DWMWCP_DEFAULT
constexpr DWORD kWinFrameCornerSquare = 1;  // DWMWCP_DONOTROUND

bool winFrameWorkForRect(const RECT& rc, vtframe::Rect* work) {
    MONITORINFO mi{};
    mi.cbSize = sizeof(mi);
    HMONITOR hm = MonitorFromRect(&rc, MONITOR_DEFAULTTONEAREST);
    if (!hm || !GetMonitorInfoW(hm, &mi)) {
        return false;
    }
    work->x = int(mi.rcWork.left);
    work->y = int(mi.rcWork.top);
    work->w = int(mi.rcWork.right - mi.rcWork.left);
    work->h = int(mi.rcWork.bottom - mi.rcWork.top);
    return true;
}

bool winFrameWorkForWindow(HWND hwnd, vtframe::Rect* work) {
    RECT wr{};
    if (!hwnd || !GetWindowRect(hwnd, &wr)) {
        return false;
    }
    return winFrameWorkForRect(wr, work);
}

}  // namespace

void setCornerPreference(quintptr handle, bool square) {
    HWND hwnd = reinterpret_cast<HWND>(handle);
    if (!hwnd) {
        return;
    }
    const DWORD pref = square ? kWinFrameCornerSquare : kWinFrameCornerDefault;
    DwmSetWindowAttribute(hwnd, kWinFrameCornerPref, &pref, sizeof(pref));
}

void fitWorkArea(quintptr handle) {
    HWND hwnd = reinterpret_cast<HWND>(handle);
    vtframe::Rect work;
    if (!hwnd || !winFrameWorkForWindow(hwnd, &work)) {
        return;
    }
    RECT cur{};
    if (GetWindowRect(hwnd, &cur) && int(cur.left) == work.x
        && int(cur.top) == work.y && int(cur.right - cur.left) == work.w
        && int(cur.bottom - cur.top) == work.h) {
        return;
    }
    SetWindowPos(hwnd, nullptr, work.x, work.y, work.w, work.h,
                 SWP_NOZORDER | SWP_NOACTIVATE | SWP_FRAMECHANGED);
}

}  // namespace vtframe_native

void WinFrameNative::handleWindowPosChanging(void* message) {
    auto* msg = static_cast<MSG*>(message);
    auto* wp = reinterpret_cast<WINDOWPOS*>(msg->lParam);
    if (!wp || m_adjusting) {
        return;
    }
    if (wp->flags & (SWP_NOMOVE | SWP_NOSIZE)) {
        return;
    }
    const LONG_PTR style = GetWindowLongPtrW(msg->hwnd, GWL_STYLE);
    if ((style & WS_MAXIMIZE) == 0) {
        return;
    }
    if (wp->cx <= 0 || wp->cy <= 0) {
        return;
    }
    // 제안된 사각형 기준 모니터(Win+Shift+방향키로 옮긴 다른 모니터 포함).
    const RECT target{ wp->x, wp->y, wp->x + wp->cx, wp->y + wp->cy };
    vtframe::Rect work;
    if (!vtframe_native::winFrameWorkForRect(target, &work)) {
        return;
    }
    // Windows는 최대화 사각형을 보이지 않는 두꺼운 테두리만큼 부풀리므로
    // 작업 영역에 0px 여백으로 고정한다.
    wp->x = work.x;
    wp->y = work.y;
    wp->cx = work.w;
    wp->cy = work.h;
}

void WinFrameNative::handleSize(void* message) {
    auto* msg = static_cast<MSG*>(message);
    const UINT wParam = UINT(msg->wParam);
    if (wParam != SIZE_MAXIMIZED && wParam != SIZE_RESTORED) {
        return;
    }
    const bool zoomed = (wParam == SIZE_MAXIMIZED)
        || (IsZoomed(msg->hwnd) != FALSE);
    if (zoomed && !m_adjusting) {
        m_adjusting = true;
        vtframe_native::fitWorkArea(m_hwnd);
        m_adjusting = false;
    }
    if (zoomed == m_maximized) {
        return;
    }
    m_maximized = zoomed;
    vtframe_native::setCornerPreference(m_hwnd, zoomed);
    emit maximizedChanged(zoomed);
}

#else

namespace vtframe_native {

void setCornerPreference(quintptr, bool) {}

void fitWorkArea(quintptr) {}

}  // namespace vtframe_native

void WinFrameNative::handleWindowPosChanging(void*) {}

void WinFrameNative::handleSize(void*) {}

#endif
