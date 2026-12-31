#include <gtest/gtest.h>

#include "WinFrameGeom.h"

namespace {

using vtframe::Hit;
using vtframe::Rect;

}  // namespace

TEST(WinFrameGeom, MaxInfoUsesWorkArea) {
  // 세로 작업표시줄(왼쪽/오른쪽), 가로 작업표시줄(위/아래) 모두 회피.
  vtframe::MaxInfo m = vtframe::maxInfoFor(Rect{ 0, 0, 1920, 1080 },
                                           Rect{ 60, 0, 1860, 1080 });
  EXPECT_EQ(m.x, 60);
  EXPECT_EQ(m.y, 0);
  EXPECT_EQ(m.w, 1860);
  EXPECT_EQ(m.h, 1080);
  m = vtframe::maxInfoFor(Rect{ 0, 0, 1920, 1080 },
                          Rect{ 0, 0, 1860, 1080 });
  EXPECT_EQ(m.x, 0);
  EXPECT_EQ(m.w, 1860);
  m = vtframe::maxInfoFor(Rect{ 0, 0, 1920, 1080 },
                          Rect{ 0, 48, 1920, 1032 });
  EXPECT_EQ(m.y, 48);
  EXPECT_EQ(m.h, 1032);
  // 음수 원점의 보조 모니터.
  m = vtframe::maxInfoFor(Rect{ -1920, -200, 1920, 1080 },
                          Rect{ -1860, -200, 1860, 1040 });
  EXPECT_EQ(m.x, 60);
  EXPECT_EQ(m.y, 0);
  EXPECT_EQ(m.w, 1860);
  EXPECT_EQ(m.h, 1040);
}

TEST(WinFrameGeom, ClampToWork) {
  // 최대화 때 부푼 제안 사각형이 작업 영역에 딱 맞게 잘린다.
  Rect r = vtframe::clampToWork(Rect{ -8, -8, 1936, 1096 },
                                Rect{ 60, 0, 1860, 1040 });
  EXPECT_EQ(r.x, 60);
  EXPECT_EQ(r.y, 0);
  EXPECT_EQ(r.w, 1860);
  EXPECT_EQ(r.h, 1040);
  r = vtframe::clampToWork(Rect{ -8, -8, 1936, 1096 },
                           Rect{ 0, 0, 1860, 1040 });
  EXPECT_EQ(r.x, 0);
  EXPECT_EQ(r.w, 1860);
}

TEST(WinFrameGeom, ResizeBorderFollowsDpi) {
  EXPECT_EQ(vtframe::resizeBorder(96), 8);
  EXPECT_EQ(vtframe::resizeBorder(144), 12);
  EXPECT_EQ(vtframe::resizeBorder(192), 16);
  EXPECT_EQ(vtframe::resizeBorder(0), 8);
  EXPECT_EQ(vtframe::resizeBorder(48), 4);
}

TEST(WinFrameGeom, FrameHitTestEightDirections) {
  const int b = 8;
  EXPECT_EQ(vtframe::frameHitTest(3, 300, 1000, 700, b, false), Hit::Left);
  EXPECT_EQ(vtframe::frameHitTest(997, 300, 1000, 700, b, false), Hit::Right);
  EXPECT_EQ(vtframe::frameHitTest(500, 2, 1000, 700, b, false), Hit::Top);
  EXPECT_EQ(vtframe::frameHitTest(500, 698, 1000, 700, b, false),
            Hit::Bottom);
  EXPECT_EQ(vtframe::frameHitTest(2, 2, 1000, 700, b, false), Hit::TopLeft);
  EXPECT_EQ(vtframe::frameHitTest(998, 2, 1000, 700, b, false), Hit::TopRight);
  EXPECT_EQ(vtframe::frameHitTest(2, 698, 1000, 700, b, false),
            Hit::BottomLeft);
  EXPECT_EQ(vtframe::frameHitTest(998, 698, 1000, 700, b, false),
            Hit::BottomRight);
  EXPECT_EQ(vtframe::frameHitTest(500, 300, 1000, 700, b, false), Hit::Client);
  // 최대화 상태에는 리사이즈 경계가 없다.
  EXPECT_EQ(vtframe::frameHitTest(2, 2, 1000, 700, b, true), Hit::Client);
}

TEST(WinFrameGeom, InteractiveWinsOverBorderAndCaption) {
  const int b = 8;
  // 창 버튼·도구 헤더 컨트롤은 최대화에서도 HTCLIENT.
  EXPECT_EQ(vtframe::resolveFrameHit(true, true, 999, 1, 1000, 700, b, true),
            Hit::Client);
  EXPECT_EQ(vtframe::resolveFrameHit(true, false, 2, 2, 1000, 700, b, false),
            Hit::Client);
  // 경계가 캡션보다 먼저다.
  EXPECT_EQ(vtframe::resolveFrameHit(false, true, 500, 2, 1000, 700, b, false),
            Hit::Top);
  EXPECT_EQ(vtframe::resolveFrameHit(false, false, 996, 300, 1000, 700, b,
                                     false),
            Hit::Right);
  // 상단 타이틀 바 빈 곳은 드래그(HTCAPTION).
  EXPECT_EQ(vtframe::resolveFrameHit(false, true, 500, 20, 1000, 700, b, true),
            Hit::Caption);
  // 타이틀 바 밖 본문은 클라이언트.
  EXPECT_EQ(vtframe::resolveFrameHit(false, false, 500, 300, 1000, 700, b,
                                     true),
            Hit::Client);
}
