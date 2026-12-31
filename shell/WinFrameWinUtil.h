#pragma once

#include <QtGlobal>

#include "WinFrameGeom.h"

// 프레임리스 QQuickWindow 핸들에 Win32 프레임 스타일을 적용한다.
// 비Windows 플랫폼에서는 모두 no-op.
namespace vtframe_native {

// WS_THICKFRAME|WS_MAXIMIZEBOX|WS_MINIMIZEBOX|WS_CAPTION|WS_SYSMENU로
// Win+방향키 스냅이 되게 하고 DWM 1px 테두리 선을 숨긴다.
void applyFrame(quintptr hwnd);

// hwnd가 있는 모니터의 전체 영역과 작업 영역(작업표시줄 제외)을 돌려준다.
bool monitorWork(quintptr hwnd, vtframe::Rect* mon, vtframe::Rect* work);

// 최대화일 때 모서리를 각지게(DONOTROUND), 복원하면 DWM 기본값으로.
void setCornerPreference(quintptr hwnd, bool square);

// 최대화된 창 사각형을 작업 영역에 0px 여백으로 고정한다.
void fitWorkArea(quintptr hwnd);

}  // namespace vtframe_native
