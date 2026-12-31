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

namespace {

// Win+방향키 스냅에 필요한 프레임 스타일. 비클라이언트 영역은 WM_NCCALCSIZE가
// 지우므로 화면에는 테두리가 그려지지 않는다.
constexpr LONG_PTR kWinFrameStyles = WS_THICKFRAME | WS_MAXIMIZEBOX |
    WS_MINIMIZEBOX | WS_CAPTION | WS_SYSMENU;
constexpr DWORD kWinFrameBorderColor = 34;  // DWMWA_BORDER_COLOR
constexpr DWORD kWinFrameColorNone = 0xFFFFFFFE;

RECT winFrameToNative(const vtframe::Rect& r) {
    RECT out{};
    out.left = r.x;
    out.top = r.y;
    out.right = r.x + r.w;
    out.bottom = r.y + r.h;
    return out;
}

vtframe::Rect winFrameFromNative(const RECT& r) {
    return vtframe::Rect{ int(r.left), int(r.top), int(r.right - r.left),
                          int(r.bottom - r.top) };
}

}  // namespace

namespace vtframe_native {

bool monitorWork(quintptr handle, vtframe::Rect* mon, vtframe::Rect* work) {
    HWND hwnd = reinterpret_cast<HWND>(handle);
    if (!hwnd) {
        return false;
    }
    MONITORINFO mi{};
    mi.cbSize = sizeof(mi);
    HMONITOR hm = MonitorFromWindow(hwnd, MONITOR_DEFAULTTONEAREST);
    if (!hm || !GetMonitorInfoW(hm, &mi)) {
        return false;
    }
    *mon = winFrameFromNative(mi.rcMonitor);
    *work = winFrameFromNative(mi.rcWork);
    return true;
}

void applyFrame(quintptr handle) {
    HWND hwnd = reinterpret_cast<HWND>(handle);
    if (!hwnd) {
        return;
    }
    const LONG_PTR style = GetWindowLongPtrW(hwnd, GWL_STYLE);
    if ((style & kWinFrameStyles) != kWinFrameStyles) {
        SetWindowLongPtrW(hwnd, GWL_STYLE, style | kWinFrameStyles);
        SetWindowPos(hwnd, nullptr, 0, 0, 0, 0,
                     SWP_NOMOVE | SWP_NOSIZE | SWP_NOZORDER |
                         SWP_NOACTIVATE | SWP_FRAMECHANGED);
    }
    // 얇은 DWM 테두리 선(1px)을 숨긴다.
    const DWORD none = kWinFrameColorNone;
    DwmSetWindowAttribute(hwnd, kWinFrameBorderColor, &none, sizeof(none));
}

}  // namespace vtframe_native

bool WinFrameNative::handleNcCalcSize(void* message, qintptr* result) {
    auto* msg = static_cast<MSG*>(message);
    if (!msg->wParam) {
        // wParam FALSE: 창 전체를 클라이언트 영역으로 둔다.
        *result = 0;
        return true;
    }
    auto* params = reinterpret_cast<NCCALCSIZE_PARAMS*>(msg->lParam);
    if (!params) {
        return false;
    }
    vtframe::Rect mon;
    vtframe::Rect work;
    const bool zoomed = IsZoomed(msg->hwnd) != FALSE;
    if (zoomed && vtframe_native::monitorWork(quintptr(msg->hwnd), &mon,
                                              &work)) {
        // 최대화: 클라이언트 영역을 작업 영역에 딱 맞춰 여백을 없앤다.
        const vtframe::Rect proposed = winFrameFromNative(params->rgrc[0]);
        params->rgrc[0] =
            winFrameToNative(vtframe::clampToWork(proposed, work));
    }
    *result = 0;
    return true;
}

// WM_GETMINMAXINFO는 최대화 크기·위치만 채우고 나머지는 Qt에 넘긴다.
// (소비하면 Qt의 최소 창 크기 ptMinTrackSize 설정이 사라진다.)
bool WinFrameNative::handleGetMinMaxInfo(void* message, qintptr* result) {
    Q_UNUSED(result);
    auto* msg = static_cast<MSG*>(message);
    auto* mi = reinterpret_cast<MINMAXINFO*>(msg->lParam);
    vtframe::Rect mon;
    vtframe::Rect work;
    if (!mi) {
        return false;
    }
    if (!vtframe_native::monitorWork(quintptr(msg->hwnd), &mon, &work)) {
        return false;
    }
    const vtframe::MaxInfo info = vtframe::maxInfoFor(mon, work);
    mi->ptMaxPosition.x = info.x;
    mi->ptMaxPosition.y = info.y;
    mi->ptMaxSize.x = info.w;
    mi->ptMaxSize.y = info.h;
    return false;
}

#else

namespace vtframe_native {

void applyFrame(quintptr) {}

bool monitorWork(quintptr, vtframe::Rect*, vtframe::Rect*) { return false; }

}  // namespace vtframe_native

bool WinFrameNative::handleNcCalcSize(void*, qintptr*) { return false; }

bool WinFrameNative::handleGetMinMaxInfo(void*, qintptr*) { return false; }

#endif
