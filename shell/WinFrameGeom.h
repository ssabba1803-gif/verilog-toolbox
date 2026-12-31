#pragma once

// Windows 프레임리스 창용 순수 기하 계산: 작업 영역 기준 최대화 범위와
// DPI 반영 8방향 리사이즈·캡션 히트 테스트. 플랫폼 API에 의존하지 않는다.
namespace vtframe {

struct Rect {
    int x = 0;
    int y = 0;
    int w = 0;
    int h = 0;
};

struct MaxInfo {
    int x = 0;
    int y = 0;
    int w = 0;
    int h = 0;
};

enum class Hit {
    Client,
    Caption,
    Left,
    Right,
    Top,
    Bottom,
    TopLeft,
    TopRight,
    BottomLeft,
    BottomRight,
};

// WM_GETMINMAXINFO: ptMaxPosition은 모니터 원점 기준, ptMaxSize는 작업 영역.
MaxInfo maxInfoFor(const Rect& monitor, const Rect& work);

// 제안된 창 사각형을 작업 영역 안으로 자른다(작업표시줄이 어느 변에 있어도).
Rect clampToWork(const Rect& proposed, const Rect& work);

// 리사이즈 경계 두께(px): 96 DPI에서 10px, DPI 비례 반올림, 최소 8px.
int resizeBorder(int dpi);

// 창 로컬 픽셀 히트 테스트. 최대화 상태에는 리사이즈 경계가 없다.
Hit frameHitTest(int x, int y, int w, int h, int border, bool maximized);

// 우선순위: (1) 비최대화 리사이즈 경계 — edgeExempt(우측 상단 창 버튼)만
// 예외. (2) 상호작용 컨트롤 Client. (3) 캡션(드래그) 띠.
Hit resolveFrameHit(bool interactive, bool caption, bool edgeExempt, int x,
                    int y, int w, int h, int border, bool maximized);

}  // namespace vtframe
